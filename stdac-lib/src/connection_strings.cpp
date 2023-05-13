/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#include "connection_strings.hpp"

namespace stdac
{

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

void connection_string_parser::parse()
{

}

}