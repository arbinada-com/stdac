/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#include <string>
#include "stdac/variants.hpp"



#pragma once

namespace stdac
{

class cmd_param
{
public:
    cmd_param();
    explicit cmd_param(const std::string& name);
    cmd_param(const std::string& name, const dbvariant& v);
    cmd_param(const std::string& name, dbvariant&& v);
    cmd_param(const cmd_param&) = default;
    cmd_param& operator =(const cmd_param&) = default;
    cmd_param(cmd_param&&) = default;
    cmd_param& operator =(cmd_param&&) = default;
public:
    const std::string& name() const { return m_name; }
    const dbvariant& value() const { return m_value; }
    void value(const dbvariant& v) { m_value = v; }
private:
    std::string m_name;
    dbvariant   m_value;
};



class command
{
public:
    command();
};

}
