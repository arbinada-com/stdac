/*
 ST DAC for C++
 (c) 2023-2026 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once
#include "stdac/code_generators.hpp"

namespace stdac::meta
{

class sql_data_type_mapper_mssql : public sql_data_type_mapper
{
public:
    std::string to_sql(const sql_type_t& type) const override;
};

}