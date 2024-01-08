/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */

#pragma once

#include <string>
#include <memory>
#include <vector>
#include <map>
#include "stdac/variants.hpp"
#include "stdac/metadata.hpp"
#include "stdac/exceptions.hpp"

namespace stdac
{

class field
{
public:
    explicit field(const meta::column& col);
    field(const meta::column& col, const dbvariant& val);
    field(const meta::column& col, dbvariant&& val);
    field(const field&) = default;
    field& operator =(const field&) = delete;
    field(field&&) = default;
    field& operator =(field&&) = delete;
public:
    field& operator =(const dbvariant& value);
public:
    const meta::column& column() const;
    const dbvariant& value() const;
    void value(const dbvariant& new_value);
    void value(dbvariant&& new_value);
private:
    const meta::column& m_col;
    dbvariant           m_value;
};


class datarow
{
    using datafields_t = std::vector<field>;
public:
    using size_type = typename datafields_t::size_type;
public:
    datarow() = delete;
    explicit datarow(const meta::columns& columns);
    datarow(const meta::columns& columns, const values_t& values);
    datarow(const meta::columns& columns, values_t&& values);
    datarow(const datarow&) = default;
    datarow& operator =(const datarow&) = delete;
    datarow(datarow&&) = default;
    datarow& operator =(datarow&&) = delete;
public:
    const meta::column& columns(meta::columns::size_type index) const { return m_cols[index]; }
    const meta::column& columns(const std::string& name) const { return m_cols[name]; }
    field& fields(const size_type index);
    field& fields(const std::string& name);
    const field& fields(const size_type index) const;
    const field& fields(const std::string& name) const;
    field& operator[](const size_t index) { return fields(index); }
    field& operator[](const std::string& name) { return fields(name); }
    const field& operator[](const size_t index) const { return fields(index); }
    const field& operator[](const std::string& name) const { return fields(name); }
    size_type size() const { return m_fields.size(); }
private:
    void check_values(values_t::size_type values_size);
private:
    const meta::columns& m_cols;
    datafields_t         m_fields;
};


class dataset
{
public:
    using data_t = std::vector<datarow>;
    using iterator = typename data_t::iterator;
    using const_iterator = typename data_t::const_iterator;
    using size_type = typename data_t::size_type;
public:
    dataset() = default;
public:
    void clear();
    datarow& push_back(void);
    datarow& push_back(const values_t& values);
    datarow& push_back(values_t&& values);
public:
    iterator begin() noexcept(true) { return m_data.begin(); }
    iterator end()   noexcept(true) { return m_data.end(); }
    const_iterator cbegin() const noexcept(true) { return m_data.cbegin(); }
    const_iterator cend()   const noexcept(true) { return m_data.cend(); }
    size_type size() const noexcept(true) { return m_data.size(); }
public:
    const meta::columns& columns() const { return m_cols; }
    const meta::column& columns(const meta::columns::size_type index) const;
    void set_columns(meta::columns&& cols);
private:
    meta::columns m_cols;
    data_t        m_data;
};


class cols_values_size_diff_exception : public stdac::exception
{
public:
    cols_values_size_diff_exception(meta::columns::size_type cols_size, values_t::size_type values_size);
};

}
