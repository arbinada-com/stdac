/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */

#pragma once

#include <string>
#include <memory>
#include "stdac/variants.hpp"

namespace stdac
{


class dbcolumn
{
public:
    explicit dbcolumn(const std::string& name);
    dbcolumn(const dbcolumn&) = default;
    dbcolumn& operator =(const dbcolumn&) = default;
    dbcolumn(dbcolumn&&) = default;
    dbcolumn& operator =(dbcolumn&&) = default;
public:
    const std::string& name() const;
private:
    std::string m_name;
};

using dbcolumn_sptr_t = std::shared_ptr<dbcolumn>;


class dbfield
{
public:
    explicit dbfield(dbcolumn_sptr_t col);
    dbfield(dbcolumn_sptr_t col, const dbvariant& val);
    dbfield(dbcolumn_sptr_t col, dbvariant&& val);
    dbfield(const dbfield&) = default;
    dbfield& operator =(const dbfield&) = default;
    dbfield(dbfield&&) = default;
    dbfield& operator =(dbfield&&) = default;
public:
    const dbcolumn& column() const;
    const dbvariant& value() const;
    void value(const dbvariant& new_value);
    void value(dbvariant&& new_value);
private:
    dbcolumn_sptr_t m_col;
    dbvariant m_value;
};


class dbrecord
{
public:
    dbrecord();
public:

};


class recordset
{

};

}
