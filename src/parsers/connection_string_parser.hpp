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
    std::string accept_name(const std::string& s, size_t& pos);
    std::string accept_value(const std::string& s, size_t& pos);
    static bool is_whitespace(char c);
    void skip_whitespaces(const std::string& s, size_t& pos);
    static int parse_value_int(const std::string& value);
private:
    const char DELIMITER = ';';
    using rules_t = std::map<
        std::string,
        std::function<void(const std::string&, connection_string_data&)>
    >;
    static rules_t m_rules;
};

}
