/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once

#include <string>
#include <map>

namespace stdac
{

enum class data_provider_t
{
    unknown    =  0,
    mysql      = 40,
    oracle     = 50,
    postgresql = 60,
    sqlserver  = 70
};


class provider_info
{
public:
    provider_info() = delete;
    explicit provider_info(const data_provider_t provider_type);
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
    static std::string to_name(const data_provider_t provider_type);
private:
    std::string     m_name;
    data_provider_t m_provider_type;
private:
    using rules_t = std::map<std::string, data_provider_t>;
    static rules_t m_rules;
};

}
