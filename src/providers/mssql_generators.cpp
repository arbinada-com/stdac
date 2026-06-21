/*
 ST DAC for C++
 (c) 2023-2026 Serguei Tarassov <serge@arbinada.com>
 */
#include "mssql_generators.hpp"
#include "mssql_metadata.hpp"
#include "stdac/string_utils.hpp"


namespace stdac
{

/*
 * code_gen_policy_mssql
 */
code_gen_policy_mssql::code_gen_policy_mssql()
    : code_gen_policy_sql()
{
    m_lquote = "[";
    m_rquote = "]";
    m_mapper = std::make_unique<meta::sql_data_type_mapper_mssql>();
}

/*
 * code_gen_sql_table_mssql
 */
code_gen_sql_table_mssql::code_gen_sql_table_mssql()
    : code_gen_sql_table()
{
    m_policy = std::make_unique<code_gen_policy_mssql>();
}

/*
 * code_gen_mssql
 */
code_gen_mssql::code_gen_mssql()
    : code_gen_sql()
{
    m_policy = std::make_unique<code_gen_policy_mssql>();
}

code_gen_sql_table_ptr code_gen_mssql::table_gen() const
{
    return std::make_unique<code_gen_sql_table_mssql>();
}

}