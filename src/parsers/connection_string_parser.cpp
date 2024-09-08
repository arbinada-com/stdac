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
    // Pooling configuration
    rules.emplace("MAX POOL SIZE", [&](const std::string& value, connection_string_data& data){ data.m_max_pool_size = parse_value_int(value); });
    rules.emplace("MIN POOL SIZE", [&](const std::string& value, connection_string_data& data){ data.m_min_pool_size = parse_value_int(value); });
    return rules;
}();


connection_string_parser::connection_string_parser()
{}

connection_string_data connection_string_parser::parse(const std::string& cs)
{
    connection_string_data data(cs);
    size_t pos = 0, lastpos = -1;
    while (pos < cs.size())
    {
        pos = cs.find("=", lastpos + 1);
        if (pos == cs.npos)
            throw stdac::invalid_connection_string_exception(cs);
        std::string name = strutils::trim(cs.substr(lastpos + 1, pos - lastpos - 1));
        if (name.empty())
            throw stdac::invalid_connection_string_exception(cs);
        lastpos = pos;
        pos = cs.find(";", lastpos + 1);
        if (pos == cs.npos)
            pos = cs.size();
        std::string value = strutils::trim(cs.substr(lastpos + 1, pos - lastpos - 1));
        auto rule_it = m_rules.find(strutils::to_upper(name));
        if (rule_it != m_rules.end())
            rule_it->second(value, data);
        else
            throw stdac::invalid_connection_string_exception(strutils::format("Unknown_parameter '{}'", name));
        lastpos = pos;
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
