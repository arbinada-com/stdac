/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once

namespace stdac
{

enum class data_provider_t
{
    unknown    =  0,
    mysql      = 400,
    oracle     = 500,
    postgresql = 600,
    sqlserver  = 700
};

/* Required for predefined handler signatures when not all params are used */
template<class T> void ignore_param( const T& ) { }

}
