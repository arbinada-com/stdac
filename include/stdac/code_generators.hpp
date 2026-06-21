/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once
#include <string>
#include <memory>
#include "stdac/data_providers.hpp"
#include "stdac/metadata.hpp"

namespace stdac
{

/*
 * Basic SQL generators
 */
class code_gen_policy_sql
{
public:
    code_gen_policy_sql();
    virtual ~code_gen_policy_sql() {}
public:
    const std::string& lquote() const { return m_lquote; }
    const std::string& rquote() const { return m_rquote; }
    const meta::sql_data_type_mapper& data_type_mapper() const { return *m_mapper; }
    std::string quote_name(const std::string& name, bool use_quotes = true) const;
    std::string quote_name(const meta::qualified_name& name, bool use_quotes = true) const;
    const std::string& indent() const { return m_indent; }
protected:
    std::string m_lquote;
    std::string m_rquote;
    std::string m_indent;
    std::unique_ptr<meta::sql_data_type_mapper> m_mapper;
};

using code_gen_policy_sql_ptr = std::unique_ptr<code_gen_policy_sql>;


class code_gen_sql_table
{
public:
    class table_gen_options
    {
    public:
        bool if_exists = false;
        bool quoted_names = true;
    };

public:
    code_gen_sql_table();
    virtual ~code_gen_sql_table() {}
public:
    table_gen_options& options() noexcept(true) { return m_options; }
    const table_gen_options& options() const noexcept(true) { return m_options; }
public:
    virtual std::string create_table(const meta::table& table_def) const;
public:
    virtual std::string to_col_def(const meta::column& col) const;
protected:
    code_gen_policy_sql_ptr m_policy;
    table_gen_options       m_options;
};

using code_gen_sql_table_ptr = std::unique_ptr<code_gen_sql_table>;


class code_gen_sql
{
public:
    code_gen_sql();
    virtual ~code_gen_sql() {}
public:
    virtual code_gen_sql_table_ptr table_gen() const;
protected:
    code_gen_policy_sql_ptr m_policy;
};


class code_gen_factory
{
public:
    static std::unique_ptr<code_gen_sql> create_sql(const data_provider_t type);
};


}