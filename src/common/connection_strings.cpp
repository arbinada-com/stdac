/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#include "connection_strings.hpp"

namespace stdac
{

/*
 * connection_string_data
 */

connection_string_data::connection_string_data(const std::string& cs)
    : m_raw_value(cs),
      m_provider_type(data_provider_t::unknown)
{}

}
