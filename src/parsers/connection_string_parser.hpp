/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */

#pragma once

#include <string>
#include <map>
#include <optional>
#include <functional>
#include "common/connection_strings.hpp"

namespace stdac
{

class connection_string_parser
{
public:
    connection_string_parser();
public:
    connection_string_data parse(const std::string& cs);
private:
    static int parse_value_int(const std::string& value);
private:
    using rules_t = std::map<
        std::string,
        std::function<void(const std::string&, connection_string_data&)>
    >;
    static rules_t m_rules;
};

}
