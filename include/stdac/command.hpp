/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once

#include <string>
#include "stdac/dbtypes.hpp"
#include "stdac/connection.hpp"
#include "stdac/variants.hpp"
#include "stdac/containers.hpp"
#include "stdac/reader.hpp"


namespace stdac
{

class cmd_param
{
public:
    cmd_param();
    explicit cmd_param(const std::string& name);
    cmd_param(const std::string& name, const dbvariant& v);
    cmd_param(const std::string& name, dbvariant&& v);
    cmd_param(const cmd_param&) = default;
    cmd_param& operator =(const cmd_param&) = default;
    cmd_param(cmd_param&&) = default;
    cmd_param& operator =(cmd_param&&) = default;
public:
    const std::string& name() const noexcept(true) { return m_name; }
    const dbvariant& value() const noexcept(true) { return m_value; }
    void value(const dbvariant& v) { m_value = v; }
private:
    std::string m_name;
    dbvariant   m_value;
};


class cmd_params : public named_collection<dbvariant>
{
public:
    cmd_params()
        : named_collection<dbvariant>(true)
    {}
};


class command
{
public:
    command() = delete;
    explicit command(connection& conn);
    command(connection& conn, const std::string& text);
    command(connection& conn, std::string&& text);
    command(const command&) = delete;
    command(command&&) = delete;
    command& operator =(const command&) = delete;
    command& operator =(command&&) = delete;
public:
    // Returns the number of rows affected by the last SQL statement executed
    row_count_t affected_rows() const noexcept(true) { return m_affected_rows; }
    row_count_t exec();
    data_reader_ptr_t execute_reader();
public:
    char param_prefix() const { return m_param_prefix; }
    void param_prefix(const char value) { m_param_prefix = value; }
    const cmd_params& params() const { return m_params; }
    cmd_params& params() { return m_params; }
private:
    std::string apply_params();
private:
    char m_param_prefix = '@';
    connection& m_conn;
    cmd_params  m_params;
    row_count_t m_affected_rows = 0;
    std::string m_text;
};

}
