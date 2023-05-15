/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once

#include <string>
#include <memory>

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
    void execute();
    void cancel();
public: // Properties
    const std::string& connection_string() const;
private:
    class connection_impl;
    std::unique_ptr<connection_impl> m_impl;
};

}