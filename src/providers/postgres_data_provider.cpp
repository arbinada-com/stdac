/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#include "postgres_data_provider.hpp"
#include <sstream>
#include "stdac/exceptions.hpp"

namespace stdac
{

class postgres_helper
{
public:
    static constexpr int DEFAULT_PORT = 5432;
    static constexpr int DEFAULT_CONNECT_TIMEOUT_SEC = 30;
public:
    static std::string to_conn_str(const connection_string_data& cs)
    {
        // libpq connection string format: https://www.postgresql.org/docs/14/libpq-connect.html
        std::stringstream result;
        result << "host=" << cs.server_name()
               << " port=" << (cs.server_port().has_value() ? cs.server_port().value() : DEFAULT_PORT)
               << " dbname=" << cs.database()
               << " user=" << cs.user_name()
               << " password=" + cs.password()
               << " connect_timeout=" << (cs.connect_timeout_sec().has_value() ? cs.connect_timeout_sec().value() : DEFAULT_CONNECT_TIMEOUT_SEC)
        ;
        return result.str();
    }
};

/*
 * postgres_data_provider
 */
postgres_data_provider::postgres_data_provider(const connection_string_data& cs)
    : base_t(cs)
{}

void postgres_data_provider::open()
{
    if (!is_open())
    {
        m_connection_state = connection_state_t::cs_connecting;
        std::string conn_str = postgres_helper::to_conn_str(m_cs);
        m_connection = PQconnectdb(conn_str.c_str());
        if (PQstatus(m_connection) != CONNECTION_OK)
        {
            m_connection_state = connection_state_t::cs_closed;
            std::string msg = PQerrorMessage(m_connection);
            PQfinish(m_connection);
            throw stdac::exception(msg);
        }
        m_connection_state = connection_state_t::cs_open;
    }
}

void postgres_data_provider::close()
{
    PQfinish(m_connection);
    m_connection_state = connection_state_t::cs_closed;
}

connection_state_t postgres_data_provider::connection_state() const
{
    return m_connection_state;
}

}
