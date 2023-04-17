/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once

#include <string>

namespace stdac
{

class provider_info
{
public:
    enum class dbms_t
    {
        unknown,
        mssql,
        oracle,
        postgresql
    };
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
private:
    std::string m_name;
    dbms_t m_dbms;
};

}
