/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once

#include <string>
#include <map>
#include "stdac/data_providers.hpp"

namespace stdac
{

class provider_type_parser
{
public:
    provider_type_parser();
public:
    static data_provider_t parse(const std::string& provider_name);
    static data_provider_t parse(const std::wstring& provider_name);
    static std::string to_name(const data_provider_t provider_type);
private:
    using rules_t = std::map<std::string, data_provider_t>;
    static rules_t m_rules;
};

}
