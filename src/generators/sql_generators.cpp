/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */

#include "stdac/code_generators.hpp"
#include "stdac/string_utils.hpp"

namespace stdac
{

/*
 * code_gen_policy_sql
 */
code_gen_policy_sql::code_gen_policy_sql()
    : m_lquote("\""), m_rquote("\""),
    m_mapper(std::make_unique<meta::sql_data_type_mapper>())
{}

/*
 * code_gen_sql_table
 */
code_gen_sql_table::code_gen_sql_table()
    : m_policy(std::make_unique<code_gen_policy_sql>())
{}

std::string code_gen_sql_table::create_table(const meta::table& table_def) const
{
    // Generates CREATE TABLE statement for Microsoft SQL Server
    const auto& lq = m_options.quoted_names ? m_policy->lquote() : "";
    const auto& rq = m_options.quoted_names ? m_policy->rquote() : "";

    const auto& qn = table_def.name();
    const std::string qname = qn.schema_name().empty()
        ? strutl::format("{}{}{}", lq, qn.object_name(), rq)
        : strutl::format("{}{}{}.{}{}{}", lq, qn.schema_name(), rq, lq, qn.object_name(), rq);

    stdac::strings_t col_defs;
    for (const auto& col : table_def.cols())
        col_defs.push_back(strutl::format(
            "    {}{}{} {}",
            lq, col->name(), rq, m_policy->data_type_mapper().to_sql(col->type()))
        );

    const std::string header = m_options.if_exists
        ? strutl::format("CREATE TABLE IF NOT EXISTS {}", qname)
        : strutl::format("CREATE TABLE {}", qname);

    return strutl::format("{} (\n{}\n)", header, strutl::join(col_defs, ",\n"));
}

/*
 * code_gen_sql
 */
code_gen_sql::code_gen_sql()
    : m_policy(std::make_unique<code_gen_policy_sql>())
{}

code_gen_sql_table_ptr code_gen_sql::table_gen() const
{
    return std::make_unique<code_gen_sql_table>();
}

}