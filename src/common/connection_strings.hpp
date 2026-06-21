/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */

#pragma once

#include <string>
#include <map>
#include <optional>
#include <functional>
#include "stdac/data_providers.hpp"

namespace stdac
{

class connection_string_data
{
    friend class connection_string_parser;
public:
    using driver_specifics_t = std::string;
public:
    connection_string_data() = default;
    explicit connection_string_data(const std::string& cs);
    connection_string_data(const connection_string_data&) = default;
    connection_string_data(connection_string_data&&) = default;
    connection_string_data& operator =(const connection_string_data&) = default;
    connection_string_data& operator =(connection_string_data&&) = default;
public: // Connection properties
    const std::optional<int>& connect_timeout_sec() const { return m_connect_timeout_sec; }
    const std::string&        database()            const { return m_database; }
    const std::string&        driver_name()         const { return m_driver_name; }
    const std::string&        password()            const { return m_password; }
    data_provider_t           provider_type()       const { return m_provider_type; }
    const std::string&        server_name()         const { return m_server_name; }
    const std::optional<int>& server_port()         const { return m_server_port; }
    const std::string&        user_name()           const { return m_user_name; }
    bool                      is_trusted()          const { return m_is_trusted; }
    const driver_specifics_t& driver_specifics()    const { return m_driver_specifics; }
public: // Pooling configuration
    const std::optional<int>& max_pool_size() const { return  m_max_pool_size; }
    const std::optional<int>& min_pool_size() const { return m_min_pool_size; }
public:
    const std::string& raw_value() const { return m_raw_value; };
private:
    std::string m_raw_value;
private:
    std::optional<int> m_connect_timeout_sec;
    std::string        m_database;
    std::string        m_driver_name;
    std::string        m_password;
    data_provider_t    m_provider_type;
    std::string        m_server_name;
    std::optional<int> m_server_port;
    std::string        m_user_name;
    bool               m_is_trusted = false;
    driver_specifics_t m_driver_specifics;
private:
    std::optional<int> m_max_pool_size;
    std::optional<int> m_min_pool_size;
};

}
