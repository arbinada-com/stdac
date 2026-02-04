/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#include "stdac/connection_state.hpp"
#include "stdac/string_utils.hpp"


namespace stdac
{

std::string to_string(connection_state_t value)
{
    return connection_state(value).name();
}

/*
 * connection_state
 */
connection_state::connection_state()
    : m_value(connection_state_t::cs_closed)
{}

connection_state::connection_state(connection_state_t value)
    : m_value(value)
{}

#define case_connection_state(type) \
    case connection_state_t::type: return #type
//
std::string connection_state::name() const
{
    switch (m_value)
    {
    case_connection_state(cs_closed);
    case_connection_state(cs_connecting);
    case_connection_state(cs_open);
    case_connection_state(cs_executing);
    case_connection_state(cs_fetching);
    case_connection_state(cs_broken);
    case_connection_state(cs_error);
    }
    return "unknown";
}
//
#undef case_connection_state

std::string connection_state::to_string() const
{
    return strutl::format("{} ({})", name(), static_cast<int>(m_value));
}

/*
 * connection_state_t_guard
 */
connection_state_t_guard::connection_state_t_guard(connection_state_t& var, connection_state_t new_value)
    : m_var(var)
{
    m_old_value = m_var;
    m_var = new_value;
}

connection_state_t_guard::~connection_state_t_guard()
{
    m_var = m_old_value;
}


}
