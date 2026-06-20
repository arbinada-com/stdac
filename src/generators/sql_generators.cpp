/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */

#include "sql_generators.hpp"
#include "stdac/string_utils.hpp"

namespace stdac
{

/*
 * sql_gen_policy
 */
sql_gen_policy::sql_gen_policy()
    : m_lquote("\""), m_rquote("\""),
    m_mapper(std::move(meta::sql_data_type_mapper()))
{}

/*
 * table_gen
 */

std::string table_gen::create_table() const
{
    // Generates CREATE TABLE statement for Microsoft SQL Server
    const auto& lq = m_policy.lquote();
    const auto& rq = m_policy.rquote();

    const auto& qn = m_table_def.name();
    const std::string qname = qn.schema_name().empty()
        ? strutl::format("{}{}{}", lq, qn.object_name(), rq)
        : strutl::format("{}{}{}.{}{}{}", lq, qn.schema_name(), rq, lq, qn.object_name(), rq);

    stdac::strings_t col_defs;
    for (const auto& col : m_table_def.cols())
        col_defs.push_back(strutl::format(
            "    {}{}{} {}",
            lq, col->name(), rq, m_policy.data_type_mapper().to_sql(col->type()))
        );

    const std::string header = m_options.if_exists
        ? strutl::format("CREATE TABLE IF NOT EXISTS {}", qname)
        : strutl::format("CREATE TABLE {}", qname);

    return strutl::format("{} (\n{}\n)", header, strutl::join(col_defs, ",\n"));
}


}