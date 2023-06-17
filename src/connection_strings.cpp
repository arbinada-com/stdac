/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#include "connection_strings.hpp"
#include "stdac/exceptions.hpp"
#include "utils/string_utils.hpp"

namespace stdac
{

/*
 * connection_string_parser
 */
connection_string_parser::rules_t connection_string_parser::m_rules = []
{
    rules_t rules;
    // Connection properties
    rules.emplace("CONNECTION TIMEOUT", [&](const std::string& value, connection_string_parser& cs){ cs.m_connect_timeout_sec = cs.parse_value_int(value); });
    rules.emplace("DATABASE", [&](const std::string& value, connection_string_parser& cs){ cs.m_database = value; });
    rules.emplace("PASSWORD", [&](const std::string& value, connection_string_parser& cs){ cs.m_password = value; });
    rules.emplace("PROVIDER", [&](const std::string& value, connection_string_parser& cs){ cs.m_provider_type = provider_info::parse(value); });
    rules.emplace("SERVER", [&](const std::string& value, connection_string_parser& cs){ cs.m_server_name = value; });
    rules.emplace("PORT", [&](const std::string& value, connection_string_parser& cs){ cs.m_server_port = cs.parse_value_int(value); });
    rules.emplace("USER", [&](const std::string& value, connection_string_parser& cs){ cs.m_user_name = value; });
    // Pooling configuration
    rules.emplace("MAX POOL SIZE", [&](const std::string& value, connection_string_parser& cs){ cs.m_max_pool_size = cs.parse_value_int(value); });
    rules.emplace("MIN POOL SIZE", [&](const std::string& value, connection_string_parser& cs){ cs.m_min_pool_size = cs.parse_value_int(value); });
    return rules;
}();


connection_string_parser::connection_string_parser(const std::string& cs)
    : m_raw_value(cs)
{
    parse();
}

void connection_string_parser::clear()
{
    m_connect_timeout_sec.reset();
    m_server_port.reset();
    m_max_pool_size.reset();
    m_min_pool_size.reset();
}

void connection_string_parser::parse()
{
    clear();
    size_t pos = 0, lastpos = -1;
    while (pos < m_raw_value.size())
    {
        pos = m_raw_value.find("=", lastpos + 1);
        if (pos == m_raw_value.npos)
            throw stdac::invalid_connection_string_exception(m_raw_value);
        std::string name = strutils::trim(m_raw_value.substr(lastpos + 1, pos - lastpos - 1));
        if (name.empty())
            throw stdac::invalid_connection_string_exception(m_raw_value);
        lastpos = pos;
        pos = m_raw_value.find(";", lastpos + 1);
        if (pos == m_raw_value.npos)
            pos = m_raw_value.size();
        std::string value = strutils::trim(m_raw_value.substr(lastpos + 1, pos - lastpos - 1));
        auto rule_it = m_rules.find(strutils::to_upper(name));
        if (rule_it != m_rules.end())
            rule_it->second(value, *this);
        else
            throw stdac::invalid_connection_string_exception(m_raw_value, "Unknown_parameter '{}'", name);
        lastpos = pos;
    }
    if (m_provider_type == data_provider_t::unknown)
        throw stdac::invalid_connection_string_exception(m_raw_value, "Unspecified data provider");
}

int connection_string_parser::parse_value_int(const std::string& value)
{
    try
    {
        return std::stoi(value);
    }
    catch(...)
    {
        throw stdac::invalid_connection_string_exception(m_raw_value, "Invalid parameter value '{}'", value);
    }
}


}
