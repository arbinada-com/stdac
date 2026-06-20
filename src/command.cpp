/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */

#include "stdac/command.hpp"
#include "parsers/sql_param_parser.hpp"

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

command::command(connection& conn, const std::string& text)
    : m_conn(conn), m_text(text)
{}

command::command(connection& conn, std::string&& text)
    : m_conn(conn), m_text(std::move(text))
{}

row_count_t command::exec()
{
    m_affected_rows = 0;
    m_conn.open();
    m_conn.execute(apply_params());
    return m_affected_rows;
}

data_reader_ptr_t command::execute_reader()
{
    data_cursor_ptr_t cursor;
    return std::make_unique<data_reader>(std::move(cursor));
}

std::string command::apply_params()
{
    sql_param_parser pp;
    auto handler = [&](const std::string& param_name, std::string& value) -> bool {
        const auto it = m_params.find(param_name);
        if (it != m_params.cend())
        {
            //TODO to_sql_const()
            value = it->second.as_string();
            return true;
        }
        return false;
    };
    return pp.run(m_text, handler);
}

}
