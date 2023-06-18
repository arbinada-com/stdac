/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once

namespace stdac
{

enum class data_provider_t
{
    unknown    =  0,
    mysql      = 40,
    oracle     = 50,
    postgresql = 60,
    sqlserver  = 70
};

}
