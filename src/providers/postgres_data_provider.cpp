/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#include "postgres_data_provider.hpp"

namespace stdac
{

postgres_data_provider::postgres_data_provider(const connection_string_data& cs)
    : base_t(cs)
{}

void postgres_data_provider::open()
{
}

connection_state_t postgres_data_provider::connection_state() const
{
    return m_connection_state;
}

}
