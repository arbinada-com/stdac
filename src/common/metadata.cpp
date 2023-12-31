/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#include "stdac/metadata.hpp"
#include "utils/string_utils.hpp"
#include <algorithm>

namespace stdac::meta
{

/*
 * Exceptions
 */
column_not_found_exception::column_not_found_exception(const std::string& name)
    : stdac::exception(strutils::format("Column not found: {}", name))
{}

duplicate_column_exception::duplicate_column_exception(const std::string& name)
    : stdac::exception(strutils::format("Duplicate column name: {}", name))
{}



/*
 * dbcolumn
 */

column::column(const std::string& name)
    : m_name(name)
{}

const std::string& column::name() const
{
    return m_name;
}

/*
 * dbcolumns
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
    if (find(col->name()) != cend())
        throw duplicate_column_exception(col->name());
    m_cols.emplace_back(std::move(col));
}

columns columns::create_from_names(std::vector<std::string> col_names)
{
    column_ptrs_t cols;
    for (const std::string& col_name : col_names)
    {
        cols.push_back(make_unique<column>(col_name));
    }
    return columns(std::move(cols));
}

columns::const_iterator columns::find(const std::string &name) const noexcept(true)
{
    return std::find_if(
        m_cols.begin(),
        m_cols.end(),
        [&name](const column_ptr_t& col) { return strutils::equal_ci(col->name(), name); }
    );
}

columns::size_type columns::index_of(const std::string& name) const
{
    auto it = find(name);
    if (it == m_cols.end())
        throw column_not_found_exception(name);
    return it - m_cols.begin();
}

const column& columns::get_by_name(const std::string& name) const
{
    auto it = find(name);
    if (it == m_cols.end())
        throw column_not_found_exception(name);
    return **it;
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
 * qualified_name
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



}
