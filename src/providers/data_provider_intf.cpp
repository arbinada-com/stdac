/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#include "data_provider_intf.hpp"

namespace stdac
{

data_provider::data_provider(const connection_string_data& cs)
    : m_cs(cs)
{}

}
