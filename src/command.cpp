/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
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
command::command()
{

}

}
