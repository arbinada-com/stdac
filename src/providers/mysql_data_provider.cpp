/*
 ST DAC for C++
 (c) 2023-2026 Serguei Tarassov <serge@arbinada.com>
 */
#include "stdac/exceptions.hpp"
#include "stdac/string_utils.hpp"
#include <cppconn/statement.h>
#include "mysql_data_provider.hpp"

namespace stdac
{

mysql_data_provider::mysql_data_provider(const connection_string_data &cs)
    : base_t(cs)
{}

mysql_data_provider::~mysql_data_provider()
{
    try { close(); } catch (...) {}
}

void mysql_data_provider::open()
{
    if (!is_open())
    {
        m_connection_state = connection_state_t::cs_connecting;
        try
        {
            const int port = m_cs.server_port().has_value() ? m_cs.server_port().value() : DEFAULT_PORT;
            const std::string url = strutl::format("tcp://{}:{}", m_cs.server_name(), port);
            sql::Driver* driver = get_driver_instance();
            m_connection.reset(driver->connect(url, m_cs.user_name(), m_cs.password()));
            if (!m_cs.database().empty())
                m_connection->setSchema(m_cs.database());
            m_connection_state = connection_state_t::cs_open;
        }
        catch (const sql::SQLException& e)
        {
            m_connection_state = connection_state_t::cs_closed;
            throw stdac::database_exception(e.what(), e.getErrorCode());
        }
    }
}

void mysql_data_provider::close()
{
    if (m_connection)
    {
        m_connection->close();
        m_connection.reset();
    }
    m_connection_state = connection_state_t::cs_closed;
}

void mysql_data_provider::execute(const std::string &cmd_text)
{
    try
    {
        std::unique_ptr<sql::Statement> stmt(m_connection->createStatement());
        stmt->execute(cmd_text);
    }
    catch (const sql::SQLException& e)
    {
        throw stdac::database_exception(e.what(), e.getErrorCode());
    }
}

}