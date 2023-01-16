/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once
#include <string>
#include "connection_string.h"

namespace stdac
{

class connection
{
public:
    // Trabsaction control
    void begin_transaction();
    void commit_transaction();
    void rollback_transaction();
public:
    // Connection lifetime and state
    void open(const std::string& conn_str);
    void open(const connection_string& conn_str);
    void close();
    void open_schema();
public:
    // Statement control
    void execute();
    void cancel();

private:
    connection_string m_cstr;
};

}