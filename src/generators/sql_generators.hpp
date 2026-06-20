/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once
#include <string>
#include <memory>
#include "stdac/metadata.hpp"

namespace stdac
{

/*
 * Basic SQL generator policy
 */
class sql_gen_policy
{
public:
    sql_gen_policy();
    virtual ~sql_gen_policy() {}
public:
    const std::string& lquote() const { return m_lquote; }
    const std::string& rquote() const { return m_rquote; }
    const meta::sql_data_type_mapper& data_type_mapper() const { return m_mapper; }
protected:
    std::string                m_lquote;
    std::string                m_rquote;
    meta::sql_data_type_mapper m_mapper;
};


class table_gen_options
{
public:
    bool if_exists = false;
};

class table_gen
{
public:
    table_gen(const sql_gen_policy& policy, const meta::table& table_def)
        : m_policy(policy), m_table_def(table_def)
    {}
    virtual ~table_gen() {}
public:
    table_gen_options& options() noexcept(true) { return m_options; }
    const table_gen_options& options() const noexcept(true) { return m_options; }
public: // interface to define
    virtual std::string create_table() const;
protected:
    const sql_gen_policy& m_policy;
    const meta::table&    m_table_def;
    table_gen_options     m_options;
};


class sql_generator
{
public:
    sql_generator()
        : m_policy(std::make_unique<sql_gen_policy>())
    {}
    virtual ~sql_generator() {}
protected:
    std::unique_ptr<sql_gen_policy> m_policy;
};

}