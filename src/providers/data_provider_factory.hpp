/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once
#include "data_provider_intf.hpp"

namespace stdac
{

class data_provider_factory
{
public:
    static data_provider_sptr_t create(const connection_string_data& cs);
};

}
