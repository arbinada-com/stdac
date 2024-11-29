/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once

#include <string>
#include <ostream>
#include <functional>

namespace stdac
{

using subst_event_handler_func_t = std::function<bool(const std::string& param_name, std::string& value)>;

class sql_param_parser
{
public:
    static constexpr char DEFAULT_PARAM_PREFIX = '@';
public:
    sql_param_parser();
    explicit sql_param_parser(const char param_prefix);
public:
    const std::string& run(const std::string sql_text, subst_event_handler_func_t handler);
    const std::string& run(std::istream& sql_stream, subst_event_handler_func_t handler);
public:
    char param_prefix() const { return m_param_prefix; }
private:
    bool is_valid_param_char(const char c) const;
    void accept_param(const std::string& param_name, subst_event_handler_func_t handler);
private:
private:
    const char m_param_prefix = DEFAULT_PARAM_PREFIX;
    bool m_accepting_string = false;
    bool m_accepting_param  = false;
    std::string m_sql;
};

}