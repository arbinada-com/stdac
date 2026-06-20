/*
 ST DAC for C++
 (c) 2023-2026 Serguei Tarassov <serge@arbinada.com>
 */
#include "mssql_sql_generators.hpp"
#include "mssql_metadata.hpp"
#include "stdac/string_utils.hpp"


namespace stdac
{

/*
 * ddl_gen_mssql
 */
sql_gen_policy_mssql::sql_gen_policy_mssql()
    : sql_gen_policy()
{
    m_lquote = "[";
    m_rquote = "]";
    m_mapper = std::move(meta::sql_data_type_mapper_mssql());
}

}