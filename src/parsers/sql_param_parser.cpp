/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#include "sql_param_parser.hpp"
#include <sstream>

namespace stdac
{

/*
 * sql_param_parser
 */
sql_param_parser::sql_param_parser()
    : sql_param_parser(DEFAULT_PARAM_PREFIX)
{}

sql_param_parser::sql_param_parser(const char param_prefix)
    : m_param_prefix(param_prefix)
{}

const std::string& sql_param_parser::run(const std::string sql_text, subst_event_handler_func_t handler)
{
    std::istringstream sql(sql_text);
    return run(sql, handler);
}

const std::string& sql_param_parser::run(std::istream& sql_stream, subst_event_handler_func_t handler)
{
    m_sql.clear();
    std::string param_name;
     while (!sql_stream.eof())
    {
        char c = sql_stream.get();
        if (sql_stream.eof())
            break;
        if (c == '\'')
        {
            m_sql += c;
            m_accepting_string = !m_accepting_string;
        }
        else if (c == m_param_prefix)
        {
            if (m_accepting_string)
                m_sql += c;
            else {
                param_name.clear();
                m_accepting_param = true;
            }
        }
        else
        {
            if (m_accepting_param && !is_valid_param_char(c))
                accept_param(param_name, handler);
            if (m_accepting_param)
                param_name += c;
            else
                m_sql += c;
        }
    }
    if (m_accepting_param)
        accept_param(param_name, handler);
    return m_sql;
}

bool sql_param_parser::is_valid_param_char(const char c) const
{
    return c == '_' || std::isalnum(c);
}

void sql_param_parser::accept_param(const std::string& param_name, subst_event_handler_func_t handler)
{
    m_accepting_param = false;
    std::string value;
    if (handler(param_name, value))
        m_sql += value;
    else
        m_sql += m_param_prefix + param_name;
}

}