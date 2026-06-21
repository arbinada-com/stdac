/*
 ST DAC for C++
 (c) 2023-2026 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once

#include "stdac/metadata.hpp"
#include "stdac/code_generators.hpp"

namespace stdac
{

class code_gen_policy_mssql : public code_gen_policy_sql
{
public:
    code_gen_policy_mssql();
};


class code_gen_sql_table_mssql : public code_gen_sql_table
{
public:
    code_gen_sql_table_mssql();
};


class code_gen_mssql : public code_gen_sql
{
public:
    code_gen_mssql();
public:
    code_gen_sql_table_ptr table_gen() const override;
};

}