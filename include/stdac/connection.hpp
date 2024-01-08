/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once

#include <string>
#include <memory>
#include "connection_state.hpp"

namespace stdac
{

class connection
{
public:
    explicit connection(const std::string& conn_str);
    ~connection();
public: // Methods
    // Transaction control
    void begin_transaction();
    void commit_transaction();
    void rollback_transaction();
    // Connection lifetime and state
    void open();
    void close();
    void open_schema();
    // Statement control
    void execute(const std::string& cmd_text);
    void cancel();
public: // Properties
    const std::string& connection_string() const;
    connection_state_t state() const;
private:
    class connection_impl;
    std::unique_ptr<connection_impl> m_impl;
};

}
