/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once

#include <string>
#include <memory>
#include <vector>
#include <map>
#include <stdac/exceptions.hpp>

namespace stdac::meta
{

/*
 * Specific exceptions
 */
class column_not_found_exception : public stdac::exception
{
public:
    column_not_found_exception(const std::string& name);
};

class duplicate_column_exception : public stdac::exception
{
public:
    duplicate_column_exception(const std::string& name);
};


class qualified_name
{
public:
    qualified_name() = delete;
    explicit qualified_name(const std::string& object_name);
    qualified_name(const std::string& schema_name, const std::string& object_name);
    qualified_name(const std::string& database_name, const std::string& schema_name, const std::string& object_name);
    qualified_name(const qualified_name&) = default;
    qualified_name& operator =(const qualified_name&) = default;
    qualified_name(qualified_name&&) = default;
    qualified_name& operator =(qualified_name&&) = default;
public:
    std::string schema_name() const;
    std::string object_name() const;
protected:
    std::string m_database_name;
    std::string m_schema_name;
    std::string m_object_name;
};


enum class sql_type_t
{
    st_unknown,
    st_bigint,
    st_blob,
    st_bool,
    st_bytes,
    st_date,
    st_datetime,
    st_decimal,
    st_float,
    st_int,
    st_json,
    st_money,
    st_smallint,
    st_string,
    st_text,
    st_timestamp,
    st_wstring,
    st_xml
};

class sql_data_type
{
public:
    explicit sql_data_type(const sql_type_t type);
    sql_data_type(const sql_type_t type, const std::size_t size);
    sql_data_type(const sql_type_t type, const std::size_t size, const std::size_t precision);
    sql_data_type(const sql_data_type&) = default;
    sql_data_type& operator =(const sql_data_type&) = default;
    sql_data_type(sql_data_type&&) = default;
    sql_data_type& operator =(sql_data_type&&) = default;
public:
    bool has_size() const { return m_size > 0; }
    bool has_precision() const { return m_precision > 0; }
    sql_type_t sql_type() const { return m_sql_type; }
    void sql_type(const sql_type_t value) { m_sql_type = value; }
    std::size_t size() const { return m_size; }
    void size(const std::size_t value) { m_size = value; }
    std::size_t precision() const { return m_precision; }
    void precision(const std::size_t value) { m_precision = value; }
private:
    sql_type_t  m_sql_type;
    std::size_t m_size = 0;
    std::size_t m_precision = 0;
};


/*
 * Basic implementation SQL data type mapping
 */
class sql_data_type_mapper
{
public:
    virtual std::string to_sql(const sql_type_t& type) const;
    virtual std::string to_sql(const sql_data_type& type) const;
};


class column
{
public:
    explicit column(const std::string& name);
    column(const std::string& name, const sql_data_type type, const bool nullable = true);
    column(const column&) = default;
    column& operator =(const column&) = default;
    column(column&&) = default;
    column& operator =(column&&) = default;
public:
    const std::string& name() const noexcept(true);
    const sql_data_type& type() const noexcept(true) { return m_type; }
    bool nullable() const noexcept(true) { return m_nullable; }
    void nullable(const bool value) noexcept(true) { m_nullable = value; }
private:
    std::string   m_name;
    sql_data_type m_type;
    bool          m_nullable;
};

using column_ptr_t = std::unique_ptr<column>;
using column_ptrs_t = std::vector<column_ptr_t>;
using column_sptr_t = std::shared_ptr<column>;


class columns
{
public:
    using data_t         = std::vector<column_ptr_t>;
    using iterator       = typename data_t::iterator;
    using const_iterator = typename data_t::const_iterator;
    using size_type      = typename data_t::size_type;
public:
    columns() = default;
    explicit columns(column_ptrs_t&& cols);
    columns(const columns&) = default;
    columns& operator =(const columns&) = delete;
    columns(columns&&) = default;
    columns& operator =(columns&&) = default;
public:
    void clear();
    void push_back(column_ptr_t col);
    template<typename ... Args>
    void push_back(Args&& ... args)
    {
        push_back(std::make_unique<meta::column>(std::forward<Args>(args)...));
    }
    static meta::columns create_from_names(std::vector<std::string> col_names);
public:
    iterator       begin()  noexcept       { return m_cols.begin(); }
    const_iterator begin()  const noexcept { return m_cols.cbegin(); }
    const_iterator cbegin() const noexcept { return m_cols.cbegin(); }
    iterator       end()    noexcept       { return m_cols.end(); }
    const_iterator end()    const noexcept { return m_cols.cend(); }
    const_iterator cend()   const noexcept { return m_cols.cend(); }
public:
    const_iterator find(const std::string& name) const noexcept(true);
    size_type index_of(const std::string& name) const;
    column& get_by_name(const std::string& name);
    const column& get_by_name(const std::string& name) const;
    const column& operator[](const size_t index) const;
    const column& operator[](const std::string& name) const;
    size_type size() const noexcept(true);
private:
    data_t m_cols;
};


class table
{
public:
    table() = delete;
    explicit table(const std::string& name);
    explicit table(qualified_name name);
    table(const table&) = delete;
    table& operator =(const table&) = delete;
    table(table&&) = default;
    table& operator =(table&&) = default;
public:
    const qualified_name& name() const noexcept(true) { return m_name; }
    columns& cols() noexcept(true) { return m_cols; }
    const columns& cols() const noexcept(true) { return m_cols; }
    column& create_column(
        const std::string& name,
        const sql_type_t type,
        const bool nullable = true,
        const std::size_t size = 0,
        const std::size_t precision = 0
    );
private:
    qualified_name m_name;
    columns        m_cols;
};

}
