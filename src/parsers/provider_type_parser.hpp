/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once

#include <string>
#include <map>
#include "common/common.hpp"

namespace stdac
{

class provider_type_parser
{
public:
    provider_type_parser();
public:
    data_provider_t parse(const std::string& provider_name);
    data_provider_t parse(const std::wstring& provider_name);
    std::string to_name(const data_provider_t provider_type);
private:
    using rules_t = std::map<std::string, data_provider_t>;
    static rules_t m_rules;
};

}
