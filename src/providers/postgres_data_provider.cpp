/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#include "postgres_data_provider.hpp"
#include <sstream>
#include <vector>
#include <algorithm>
#include "stdac/exceptions.hpp"
#include "utils/string_utils.hpp"

namespace stdac
{

class postgres_helper
{
public:
    static const int DEFAULT_PORT = 5432;
    static const int DEFAULT_CONNECT_TIMEOUT_SEC = 30;
    inline static const std::string DEFAULT_DATABASE_NAME = "postgres";
    inline static std::vector<ExecStatusType> COMMAND_ERROR_STATUSES =
    {
        PGRES_BAD_RESPONSE,
        PGRES_NONFATAL_ERROR,
        PGRES_FATAL_ERROR,
        PGRES_PIPELINE_ABORTED
    };
public:
    static void check_command_result(PGresult* result, std::vector<ExecStatusType> expected_statuses = {})
    {
        ExecStatusType status_type = PQresultStatus(result);
        bool has_error = std::any_of(
                    COMMAND_ERROR_STATUSES.cbegin(), COMMAND_ERROR_STATUSES.cend(),
                    [&](const ExecStatusType error_status) { return error_status == status_type; }
        );
        if (has_error)
        {
            std::string msg = PQresultErrorMessage(result);
            if (msg.empty())
                msg = PQresultVerboseErrorMessage(result, PQERRORS_VERBOSE, PQSHOW_CONTEXT_ERRORS);
            throw stdac::database_exception(msg, static_cast<int>(status_type));
        }
        if (expected_statuses.size() > 0)
        {
            bool as_expected = std::any_of(
                        expected_statuses.cbegin(), expected_statuses.cend(),
                        [&](const ExecStatusType expected_status) { return expected_status == status_type; }
            );
            if (!as_expected)
                throw stdac::database_exception(strutils::format("Unexpected result type: {}", to_string(status_type)));
        }
    }

    static std::string to_conn_str(const connection_string_data& cs)
    {
        // libpq connection string format: https://www.postgresql.org/docs/14/libpq-connect.html
        std::stringstream result;
        result << "host=" << cs.server_name()
               << " port=" << (cs.server_port().has_value() ? cs.server_port().value() : DEFAULT_PORT)
               << " dbname=" << (cs.database().empty() ? DEFAULT_DATABASE_NAME : cs.database())
               << " user=" << cs.user_name()
               << " password=" + cs.password()
               << " connect_timeout=" << (cs.connect_timeout_sec().has_value() ? cs.connect_timeout_sec().value() : DEFAULT_CONNECT_TIMEOUT_SEC)
        ;
        return result.str();
    }

protected:
    static std::string to_string(ExecStatusType value)
    {
        switch (value)
        {
        case PGRES_EMPTY_QUERY: return "PGRES_EMPTY_QUERY";
        case PGRES_COMMAND_OK: return "PGRES_COMMAND_OK";
        case PGRES_TUPLES_OK: return "PGRES_TUPLES_OK";
        case PGRES_COPY_OUT: return "PGRES_COPY_OUT";
        case PGRES_COPY_IN: return "PGRES_COPY_IN";
        case PGRES_BAD_RESPONSE: return "PGRES_BAD_RESPONSE";
        case PGRES_NONFATAL_ERROR: return "PGRES_NONFATAL_ERROR";
        case PGRES_FATAL_ERROR: return "PGRES_FATAL_ERROR";
        case PGRES_COPY_BOTH: return "PGRES_COPY_BOTH";
        case PGRES_SINGLE_TUPLE: return "PGRES_SINGLE_TUPLE";
        case PGRES_PIPELINE_SYNC: return "PGRES_PIPELINE_SYNC";
        case PGRES_PIPELINE_ABORTED: return "PGRES_PIPELINE_ABORTED";
        default:
            return "UNSUPPORTED";
        }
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

void postgres_data_provider::execute(const std::string& cmd_text)
{
    PGresult* res = PQexec(m_connection, cmd_text.c_str());
    try
    {
        postgres_helper::check_command_result(res, {PGRES_COMMAND_OK});
        PQclear(res);
    }
    catch (...)
    {
        PQclear(res);
        throw;
    }
}

connection_state_t postgres_data_provider::connection_state() const
{
    return m_connection_state;
}

}
