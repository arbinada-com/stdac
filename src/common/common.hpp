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

}
