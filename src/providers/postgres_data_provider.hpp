/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once
#include "data_provider_intf.hpp"

namespace stdac
{

class postgres_data_provider : public data_provider
{
    typedef data_provider base_t;
public:
    explicit postgres_data_provider(const connection_string_data& cs);
public:
    // data_provider interface
    void open() override;
    connection_state_t connection_state() const override;
private:
    connection_state_t m_connection_state = connection_state_t::cs_closed;
};

}
