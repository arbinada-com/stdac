/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once
#include <string>


namespace stdac
{

enum class connection_state_t
{
    cs_closed = 0,
    cs_connecting,
    cs_open,
    cs_executing,
    cs_fetching,
    cs_broken
};

std::string to_string(connection_state_t value);

class connection_state
{
public:
    connection_state();
    explicit connection_state(connection_state_t value);
    connection_state(const connection_state&) = default;
    connection_state(connection_state&&) = default;
    connection_state& operator =(const connection_state&) = default;
    connection_state& operator =(connection_state&&) = default;
public:
    std::string name() const;
    std::string to_string() const;
private:
    connection_state_t m_value;
};

}
