/*
 ST DAC for C++
 (c) 2023-2026 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once

#include "stdac/metadata.hpp"
#include "generators/sql_generators.hpp"

namespace stdac
{

class sql_gen_policy_mssql : public sql_gen_policy
{
public:
    sql_gen_policy_mssql();
};


class sql_generator_mssql : public sql_generator
{
public:
    sql_generator_mssql()
        : sql_generator()
    {
        m_policy.release();
        m_policy = std::make_unique<sql_gen_policy_mssql>();
    }
};

}