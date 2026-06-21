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
    m_indent("    "), // 4 spaces by default
    m_mapper(std::make_unique<meta::sql_data_type_mapper>())
{}

std::string code_gen_policy_sql::quote_name(const std::string& name, bool use_quotes) const
{
    return use_quotes ? m_lquote + name + m_rquote : name;
}

std::string code_gen_policy_sql::quote_name(const meta::qualified_name& name, bool use_quotes) const
{
    return (!name.schema_name().empty()
        ? strutl::format("{}.", quote_name(name.schema_name(), use_quotes))
        : "")
        + quote_name(name.object_name(), use_quotes)
    ;
}


/*
 * code_gen_sql_table
 */
code_gen_sql_table::code_gen_sql_table()
    : m_policy(std::make_unique<code_gen_policy_sql>())
{}

std::string code_gen_sql_table::to_col_def(const meta::column& col) const
{
    // Generates column definition for CREATE TABLE statement
    std::string result = strutl:: format(
        "{} {}",
        m_policy->quote_name(col.name(), m_options.quoted_names),
        m_policy->data_type_mapper().to_sql(col.type())
    );
    if (!col.nullable())
        result += " NOT NULL";
    return result;
}

std::string code_gen_sql_table::create_table(const meta::table& table_def) const
{
    // Generates generic CREATE TABLE statement
    std::string sql = "CREATE TABLE";
    if (m_options.if_exists)
        sql += " IF NOT EXISTS";
    sql += " " + m_policy->quote_name(table_def.name(), m_options.quoted_names);
    stdac::strings_t col_defs;
    for (const auto& col : table_def.cols())
        col_defs.push_back(strutl::format("{}{}", m_policy->indent(), to_col_def(*col)));
    sql += strutl::format(" (\n{}\n)", strutl::join(col_defs, ",\n"));
    return sql;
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