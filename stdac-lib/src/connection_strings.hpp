/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */

#pragma once

#include <string>
#include <optional>
#include "data_providers.hpp"

namespace stdac
{

class connection_string_parser
{
public:
    explicit connection_string_parser(const std::string& cs);
public: // Properties
    data_provider_t provider() const;
    const std::optional<int>& server_port() const;
public:
    const std::string& raw_value() const;
private:
    void parse();
private:
    data_provider_t m_provider;
    std::optional<int> m_server_port;
    std::string m_raw_value;
};

}