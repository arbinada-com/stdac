/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */

#include "stdac/connection.hpp"
#include "stdac/exceptions.hpp"
#include "common/connection_strings.hpp"
#include "parsers/connection_string_parser.hpp"
#include "providers/data_provider_intf.hpp"
#include "providers/data_provider_factory.hpp"

namespace stdac
{

/*
* Connection implementation
*/
class connection::connection_impl
{
private:
    connection_string_data m_cs;
    data_provider_sptr_t m_provider;

public:
    connection_impl(const std::string& conn_str)
    {
        connection_string_parser cs_parser;
        m_cs = cs_parser.parse(conn_str);
    }

public:
    const std::string& connection_string() const
    {
        return m_cs.raw_value();
    }

    bool is_closed() const
    {
        return !m_provider
                || m_provider->connection_state() == connection_state_t::cs_closed
                || m_provider->connection_state() == connection_state_t::cs_broken
                ;
    }

    bool is_open() const
    {
        return !is_closed();
    }

    connection_state_t state() const
    {
        return m_provider ? m_provider->connection_state() : connection_state_t::cs_closed;
    }


public:
    void open()
    {
        if (!m_provider)
            m_provider = data_provider_factory::create(m_cs);
        if (!is_open())
            m_provider->open();
    }

    void close()
    {
        if (is_open())
            m_provider->close();
    }

    void execute(const std::string& cmd_text)
    {
        if (!is_open())
            throw connection_not_open_exception();
        m_provider->execute(cmd_text);
    }

};


/*
* Connection fasade
*/
connection::connection(const std::string& conn_str)
    : m_impl(std::make_unique<connection_impl>(conn_str))
{}

connection::~connection()
{}

// Methods

void connection::begin_transaction()
{
}

void connection::commit_transaction()
{
}

void connection::rollback_transaction()
{
}

void connection::open()
{
    m_impl->open();
}

void connection::close()
{
    m_impl->close();
}

void connection::open_schema()
{
}

void connection::execute(const std::string& cmd_text)
{
    m_impl->execute(cmd_text);
}

void connection::cancel()
{
}

// Properties

const std::string& connection::connection_string() const
{
    return m_impl->connection_string();
}

connection_state_t connection::state() const
{
    return m_impl->state();
}


}
