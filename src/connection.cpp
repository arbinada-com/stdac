/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */

#include "stdac/connection.hpp"
#include "stdac/exceptions.hpp"
#include "connection_strings.hpp"

namespace stdac
{

/*
* Connection implementation
*/
class connection::connection_impl
{
private:
    connection_string_parser m_cs;

public:
    connection_impl(const std::string& conn_str)
        : m_cs(conn_str)
    {}

public:
    const std::string& connection_string() const
    {
        return m_cs.raw_value();
    }

    void open()
    {
        m_cs.provider_type();
        throw not_implemented_exception();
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
}

void connection::open_schema()
{
}

void connection::execute()
{
}

void connection::cancel()
{
}

// Properties

const std::string& connection::connection_string() const
{
    return m_impl->connection_string();
}


}
