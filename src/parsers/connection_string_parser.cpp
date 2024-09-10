/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#include "connection_string_parser.hpp"
#include "stdac/exceptions.hpp"
#include "utils/string_utils.hpp"
#include "provider_type_parser.hpp"

namespace stdac
{

/*
 * connection_string_parser
 */
connection_string_parser::rules_t connection_string_parser::m_rules = []
{
    rules_t rules;
    // Connection properties
    rules.emplace("CONNECTION TIMEOUT", [&](const std::string& value, connection_string_data& data){ data.m_connect_timeout_sec = parse_value_int(value); });
    rules.emplace("DATABASE", [&](const std::string& value, connection_string_data& data){ data.m_database = value; });
    rules.emplace("DRIVER", [&](const std::string& value, connection_string_data& data){ data.m_driver_name = value; });
    rules.emplace("PASSWORD", [&](const std::string& value, connection_string_data& data){ data.m_password = value; });
    rules.emplace("PROVIDER", [&](const std::string& value, connection_string_data& data){ data.m_provider_type = provider_type_parser::parse(value); });
    rules.emplace("SERVER", [&](const std::string& value, connection_string_data& data){ data.m_server_name = value; });
    rules.emplace("PORT", [&](const std::string& value, connection_string_data& data){ data.m_server_port = parse_value_int(value); });
    rules.emplace("USER", [&](const std::string& value, connection_string_data& data){ data.m_user_name = value; });
    // Driver specifics
    rules.emplace("DRIVERSPECIFICS", [&](const std::string& value, connection_string_data& data){ data.m_driver_specifics = value; });
    // Pooling configuration
    rules.emplace("MAX POOL SIZE", [&](const std::string& value, connection_string_data& data){ data.m_max_pool_size = parse_value_int(value); });
    rules.emplace("MIN POOL SIZE", [&](const std::string& value, connection_string_data& data){ data.m_min_pool_size = parse_value_int(value); });
    return rules;
}();


connection_string_parser::connection_string_parser()
{}

bool connection_string_parser::is_whitespace(char c)
{
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

void connection_string_parser::skip_whitespaces(const std::string& s, size_t& pos)
{
    while (pos < s.size() && connection_string_parser::is_whitespace(s[pos]))
        ++pos;
}

std::string connection_string_parser::accept_name(const std::string& s, size_t& pos)
{
    std::string name;
    while (pos < s.size() && s[pos] != '=')
        name += s[pos++];
    return strutils::rtrim(name);
}

std::string connection_string_parser::accept_value(const std::string& s, size_t& pos)
{
    skip_whitespaces(s, pos);
    if (pos >= s.size() || s[pos] != '=')
        throw stdac::invalid_connection_string_exception("Value expected", pos);
    skip_whitespaces(s, ++pos);
    std::string value;
    if (pos < s.size() && s[pos] == '{')
    {
        skip_whitespaces(s, ++pos);
        while (pos < s.size() && s[pos] != '}')
            value += s[pos++];
        if (pos < s.size() && s[pos] == '}')
            skip_whitespaces(s, ++pos);
        else
            throw stdac::invalid_connection_string_exception("Unterminated value: '}' expected", pos);
    }
    else if (pos < s.size())
    {
        skip_whitespaces(s, pos);
        while (pos < s.size() && s[pos] != DELIMITER)
            value += s[pos++];
    }
    if (value.empty())
        throw stdac::invalid_connection_string_exception("Value expected", pos);
    return strutils::rtrim(value);
}

connection_string_data connection_string_parser::parse(const std::string& cs)
{
    connection_string_data data(cs);
    size_t pos = 0;
    while (pos < cs.size())
    {
        skip_whitespaces(cs, pos);
        if (cs[pos] == DELIMITER)
            ++pos;
        skip_whitespaces(cs, pos);
        if (pos >= cs.size())
            break; // No more names
        std::string name = accept_name(cs, pos);
        if (name.empty())
            throw stdac::invalid_connection_string_exception("Name expected", pos);
        skip_whitespaces(cs, pos);
        std::string value = accept_value(cs, pos);
        auto rule_it = m_rules.find(strutils::to_upper(name));
        if (rule_it != m_rules.end())
            rule_it->second(value, data);
        else
            throw stdac::invalid_connection_string_exception(strutils::format("Unknown_parameter '{}'", name));
    }
    if (data.provider_type() == data_provider_t::unknown)
        throw stdac::invalid_connection_string_exception("Unspecified data provider");
    return data;
}

int connection_string_parser::parse_value_int(const std::string& value)
{
    try
    {
        return std::stoi(value);
    }
    catch(...)
    {
        throw stdac::invalid_connection_string_exception(strutils::format("Invalid parameter value '{}'", value));
    }
}


}
