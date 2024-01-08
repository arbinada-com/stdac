/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */

#include "stdac/command.hpp"

namespace stdac
{
/*
 * cmd_param
 */
cmd_param::cmd_param(const std::string& name)
    : cmd_param(name, dbnull())
{}

cmd_param::cmd_param(const std::string& name, const dbvariant& v)
    : m_name(name), m_value(v)
{}

cmd_param::cmd_param(const std::string& name, dbvariant&& v)
    : m_name(name), m_value(std::move(v))
{}

/*
 * command
 */
command::command(connection& conn)
    : command(conn, "")
{}

row_count_t command::exec()
{
    m_affected_rows = 0;
    return m_affected_rows;
}

command::command(connection& conn, const std::string& text)
    : m_conn(conn), m_text(text)
{}

command::command(connection& conn, std::string&& text)
    : m_conn(conn), m_text(std::move(text))
{}

}
