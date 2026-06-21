/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#include "stdac/metadata.hpp"
#include "stdac/string_utils.hpp"
#include <algorithm>

namespace stdac::meta
{

/*
 * Exceptions
 */
column_not_found_exception::column_not_found_exception(const std::string& name)
    : stdac::exception(strutl::format("Column not found: {}", name))
{}

duplicate_column_exception::duplicate_column_exception(const std::string& name)
    : stdac::exception(strutl::format("Duplicate column name: {}", name))
{}

/*
 * Qualified name
 */
qualified_name::qualified_name(const std::string& object_name)
    : qualified_name("", "", object_name)
{}

qualified_name::qualified_name(const std::string& schema_name, const std::string& object_name)
    : qualified_name("", schema_name, object_name)
{}

qualified_name::qualified_name(const std::string& database_name, const std::string& schema_name, const std::string& object_name)
    : m_database_name(database_name),
      m_schema_name(schema_name),
      m_object_name(object_name)
{}

std::string qualified_name::schema_name() const
{
    return m_schema_name;
}

std::string qualified_name::object_name() const
{
    return m_object_name;
}

/*
 * SQL data types
 */
sql_data_type::sql_data_type(const sql_type_t type)
    : sql_data_type(type, 0, 0)
{}

sql_data_type::sql_data_type(const sql_type_t type, const std::size_t size)
    : sql_data_type(type, size, 0)
{}

sql_data_type::sql_data_type(const sql_type_t type, const std::size_t size, const std::size_t precision)
    : m_sql_type(type), m_size(size), m_precision(precision)
{}

/*
 * Basic SQL data type mapper
 */
std::string sql_data_type_mapper::to_sql(const sql_type_t& type) const
{
    switch (type)
    {
        case sql_type_t::st_bigint:    return "BIGINT";
        case sql_type_t::st_blob:      return "BINARY LARGE OBJECT";
        case sql_type_t::st_bool:      return "BOOLEAN";
        case sql_type_t::st_bytes:     return "BINARY VARYING";
        case sql_type_t::st_date:      return "DATE";
        case sql_type_t::st_datetime:  return "DATETIME";
        case sql_type_t::st_decimal:   return "DECIMAL";
        case sql_type_t::st_float:     return "FLOAT";
        case sql_type_t::st_int:       return "INTEGER";
        case sql_type_t::st_json:      return "JSON";
        case sql_type_t::st_money:     return "NUMERIC(19, 4)";
        case sql_type_t::st_smallint:  return "SMALLINT";
        case sql_type_t::st_string:    return "CHARACTER VARYING";
        case sql_type_t::st_text:      return "CHARACTER LARGE OBJECT";
        case sql_type_t::st_timestamp: return "TIMESTAMP";
        case sql_type_t::st_wstring:   return "NATIONAL CHARACTER VARYING";
        case sql_type_t::st_xml:       return "XML";
        default:                       return "CHARACTER VARYING";
    }
}

std::string sql_data_type_mapper::to_sql(const sql_data_type& type) const
{
    const std::string base = to_sql(type.sql_type());
    switch (type.sql_type())
    {
        case sql_type_t::st_bytes:
        case sql_type_t::st_string:
        case sql_type_t::st_wstring:
            return type.has_size()
                ? strutl::format("{}({})", base, type.size())
                : base;
        case sql_type_t::st_decimal:
            return (type.has_size() && type.has_precision())
                ? strutl::format("{}({}, {})", base, type.size(), type.precision())
                : base;
        default:
            return base;
    }
}


/*
 * Column
 */

column::column(const std::string& name)
    : column(name, sql_data_type(sql_type_t::st_unknown))
{}

column::column(const std::string& name, const sql_data_type type, const bool nullable)
    : m_name(name), m_type(type), m_nullable(nullable)
{}

const std::string& column::name() const noexcept(true)
{
    return m_name;
}

/*
 * Columns
 */
columns::columns(column_ptrs_t&& cols)
{
    for (auto& col : cols)
    {
        push_back(std::move(col));
    }
    cols.clear();
}

void columns::clear()
{
    m_cols.clear();
}

void columns::push_back(column_ptr_t col)
{
    if (find(col->name()) != end())
        throw duplicate_column_exception(col->name());
    m_cols.emplace_back(std::move(col));
}

columns columns::create_from_names(std::vector<std::string> col_names)
{
    column_ptrs_t cols;
    for (const std::string& col_name : col_names)
    {
        cols.push_back(std::make_unique<column>(col_name));
    }
    return columns(std::move(cols));
}

columns::const_iterator columns::find(const std::string &name) const noexcept(true)
{
    return std::find_if(
        m_cols.begin(),
        m_cols.end(),
        [&name](const column_ptr_t& col) { return strutl::equal_ci(col->name(), name); }
    );
}

columns::size_type columns::index_of(const std::string& name) const
{
    auto it = find(name);
    if (it == m_cols.end())
        throw column_not_found_exception(name);
    return it - m_cols.begin();
}

column& columns::get_by_name(const std::string& name)
{
    auto it = find(name);
    if (it == m_cols.end())
        throw column_not_found_exception(name);
    return **it;
}

const column& columns::get_by_name(const std::string& name) const
{
    return const_cast<columns&>(*this).get_by_name(name);
}

const column& columns::operator[](const size_t index) const
{
    if (index >= m_cols.size())
        throw stdac::out_of_range_exception(index, m_cols.size());
    return *m_cols[index];
}

const column& columns::operator[](const std::string& name) const
{
    return get_by_name(name);
}

columns::size_type columns::size() const noexcept(true)
{
    return m_cols.size();
}

/*
 * Table
 */
table::table(const std::string& name)
    : table(qualified_name(name))
{}

table::table(qualified_name name)
    : m_name(name)
{}

column& table::create_column(
    const std::string& name,
    const sql_type_t type,
    const bool nullable,
    const std::size_t size,
    const std::size_t precision
)
{
    m_cols.push_back(meta::column(
        name,
        meta::sql_data_type(type, size, precision),
        nullable
    ));
    return m_cols.get_by_name(name);
}


}
