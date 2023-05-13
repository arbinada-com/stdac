/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once

#include <string>

namespace stdac
{

enum class data_provider_t
{
    unknown    =  0,
    mssql      = 30,
    mysql      = 40,
    oracle     = 50,
    postgresql = 60 
};


class provider_info
{
public:
    provider_info() = delete;
    explicit provider_info(const std::wstring& name);
    explicit provider_info(const std::string& name);
    provider_info(const provider_info&) = default;
    provider_info(provider_info&&) = default;
    provider_info& operator =(const provider_info&) = default;
    provider_info& operator =(provider_info&&) = default;
public:
    const std::string& name() const { return m_name; }
public:
    static data_provider_t parse(const std::string& provider_name);
private:
    std::string m_name;
    data_provider_t m_provider_type;
};

}
