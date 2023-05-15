/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#include "connection_strings.hpp"
#include <fmt/format.h>
#include "stdac/exceptions.hpp"
#include "utils/string_utils.hpp"

namespace stdac
{

/*
 * connection_string_parser
 */
connection_string_parser::connection_string_parser(const std::string& cs)
    : m_raw_value(cs)
{
    parse();
}

data_provider_t connection_string_parser::provider() const
{
    return m_provider;
}

const std::optional<int>& connection_string_parser::server_port() const
{
    return m_server_port;
}

const std::string& connection_string_parser::raw_value() const
{
    return m_raw_value;
}

void connection_string_parser::clear()
{
    m_connect_timeout_sec.reset();
    m_server_port.reset();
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
        if (strutils::equal_ci(name, "ConnectTimeout"))
            m_connect_timeout_sec = parse_value_int(value);
        else if (strutils::equal_ci(name, "Database"))
            m_database = value;
        else if (strutils::equal_ci(name, "Password"))
            m_password = value;
        else if (strutils::equal_ci(name, "Provider"))
            m_provider = provider_info::parse(value);
        else if (strutils::equal_ci(name, "Server"))
            m_server = value;
        else if (strutils::equal_ci(name, "ServerPort"))
            m_server_port = parse_value_int(value);
        else if (strutils::equal_ci(name, "UserName"))
            m_user_name = value;
        else
            throw stdac::invalid_connection_string_exception(m_raw_value, fmt::format("Unknown_parameter '{}'", name));
        lastpos = pos;
    }
    if (m_provider == data_provider_t::unknown)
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
        throw stdac::invalid_connection_string_exception(m_raw_value, fmt::format("Invalid parameter value '{}'", value));
    }
}


}
