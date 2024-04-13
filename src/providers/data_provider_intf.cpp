/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#include "data_provider_intf.hpp"

namespace stdac
{

data_provider::data_provider(const connection_string_data& cs)
    : m_cs(cs)
{}

bool data_provider::is_open() const
{
    return (m_connection_state != connection_state_t::cs_closed && m_connection_state != connection_state_t::cs_broken);
}

connection_state_t data_provider::connection_state() const
{
    return m_connection_state;
}

on_message_event_t& data_provider::on_message()
{
    return m_on_message;
}

}
