/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */

#pragma once

#include <string>
#include <map>
#include <optional>
#include <functional>
#include "data_providers.hpp"

namespace stdac
{

class connection_string_parser
{
public:
    explicit connection_string_parser(const std::string& cs);
public: // Connection properties
    const std::optional<int>& connect_timeout_sec() const { return m_connect_timeout_sec; }
    data_provider_t provider_type() const { return m_provider_type; }
    const std::string& server_name() const { return m_server_name; }
    const std::optional<int>& server_port() const { return m_server_port; }
public: // Pooling configuration
    const std::optional<int>& max_pool_size() const { return  m_max_pool_size; }
    const std::optional<int>& min_pool_size() const { return m_min_pool_size; }
public:
    const std::string& raw_value() const { return m_raw_value; };
private:
    void clear();
    void parse();
    int parse_value_int(const std::string& value);
private:
    std::optional<int> m_connect_timeout_sec;
    std::string m_database;
    std::string m_password;
    data_provider_t m_provider_type;
    std::string m_server_name;
    std::optional<int> m_server_port;
    std::string m_user_name;
private:
    std::optional<int> m_max_pool_size;
    std::optional<int> m_min_pool_size;
private:
    std::string m_raw_value;
private:
    using rules_t = std::map<std::string, std::function< void(const std::string&, connection_string_parser&)> >;
    static rules_t m_rules;
};

}
