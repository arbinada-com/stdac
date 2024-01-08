/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */

#include "stdac/dataset.hpp"
#include "stdac/variants.hpp"
#include "utils/string_utils.hpp"

namespace stdac
{

/*
 * dbfield
 */
field::field(const meta::column& col)
    : m_col(col)
{}

field::field(const meta::column &col, const dbvariant& val)
    : m_col(col),
      m_value(val)
{}

field::field(const meta::column &col, dbvariant&& val)
    : m_col(col),
      m_value(std::move(val))
{}

field& field::operator =(const dbvariant& value)
{
    m_value = value;
    return *this;
}


const meta::column& field::column() const
{
    return m_col;
}

const dbvariant& field::value() const
{
    return m_value;
}

void field::value(const dbvariant& new_value)
{
    m_value = new_value;
}

void field::value(dbvariant&& new_value)
{
    m_value = std::move(new_value);
}

/*
 * datarow
 */
datarow::datarow(const meta::columns &columns)
    : m_cols(columns)
{
    for (meta::columns::const_iterator it = m_cols.cbegin(); it != m_cols.cend(); ++it)
    {
        m_fields.push_back(field(**it));
    }
}

datarow::datarow(const meta::columns& columns, const values_t& values)
    : m_cols(columns)
{
    check_values(values.size());
    for (meta::columns::size_type i = 0; i < m_cols.size(); ++i)
    {
        m_fields.push_back(field(m_cols[i], values[i]));
    }
}

datarow::datarow(const meta::columns& columns, values_t&& values)
    : m_cols(columns)
{
    check_values(values.size());
    for (meta::columns::size_type i = 0; i < m_cols.size(); ++i)
    {
        m_fields.push_back(field(m_cols[i], std::move(values[i])));
    }
}

void datarow::check_values(values_t::size_type values_size)
{
    if (m_cols.size() != values_size)
        throw cols_values_size_diff_exception(m_cols.size(), values_size);
}

field& datarow::fields(const datarow::size_type index)
{
    return const_cast<field&>(static_cast<const datarow&>(*this).fields(index));
}

const field& datarow::fields(const size_type index) const
{
    if (index >= m_fields.size())
        throw stdac::out_of_range_exception(index, m_fields.size());
    return m_fields[index];
}

field& datarow::fields(const std::string& name)
{
    return const_cast<field&>(static_cast<const datarow&>(*this).fields(name));
}

const field& datarow::fields(const std::string& name) const
{
    auto index = m_cols.index_of(name);
    return fields(index);
}

/*
 * dataset
 */
void dataset::clear()
{
    m_data.clear();
    m_cols.clear();
}

datarow& dataset::push_back()
{
    m_data.push_back(datarow(m_cols));
    return m_data.back();
}

datarow& dataset::push_back(const values_t& values)
{
    m_data.push_back(datarow(m_cols, values));
    return m_data.back();
}

const meta::column& dataset::columns(const meta::columns::size_type index) const
{
    return m_cols[index];
}

void dataset::set_columns(meta::columns&& cols)
{
    clear();
    m_cols = std::move(cols);
}

/*
 * cols_values_size_diff_exception
 */
cols_values_size_diff_exception::cols_values_size_diff_exception(
    meta::columns::size_type cols_size, values_t::size_type values_size
)
    : stdac::exception(
          strutils::format("The count of columns {} is not the same as the count of specified values {}",
                           cols_size, values_size)
          )
{}


}
