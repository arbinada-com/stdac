/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#include "mssql_data_provider.hpp"
#include "utils/string_utils.hpp"

namespace stdac
{

mssql_data_provider::mssql_data_provider(const connection_string_data& cs)
    : base_t(cs)
{}

void mssql_data_provider::open()
{
    if (SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &m_env) == SQL_ERROR)
    {
        throw stdac::database_exception("Unable to allocate an environment handle", SQL_ERROR);
    }
    m_connection_state = connection_state_t::cs_open;
}

void mssql_data_provider::close()
{
    if (m_env)
    {
        try_odbc_call([&]() { return SQLFreeHandle(SQL_HANDLE_ENV, m_env); }, m_env, SQL_HANDLE_ENV);
        m_env = NULL;
    }
    m_connection_state = connection_state_t::cs_closed;
}

void mssql_data_provider::execute(const std::string& cmd_text)
{

}

connection_state_t mssql_data_provider::connection_state() const
{
    return connection_state_t::cs_closed;
}

void mssql_data_provider::try_odbc_call(data_provider_func_t func, SQLHANDLE& handle, SQLSMALLINT handle_type)
{
    RETCODE rc = func();
    if (rc != SQL_SUCCESS)
    {
        if (rc == SQL_INVALID_HANDLE)
            throw stdac::invalid_handle_exception();
        SQLSMALLINT rec_num = 0;
        SQLINTEGER  native_error;
        SQLCHAR     message[1000];
        SQLCHAR     state_name[SQL_SQLSTATE_SIZE + 1];
        while (SQLGetDiagRec(
                   handle_type, handle,
                   ++rec_num, state_name,
                   &native_error, message,
                   (SQLSMALLINT)(sizeof(message) / sizeof(SQLCHAR)), (SQLSMALLINT*)NULL
              ) == SQL_SUCCESS)
        {
            m_on_message.process(
                strutils::format(
                    "{} ({}): {})",
                    reinterpret_cast<const char*>(state_name),
                    native_error,
                    reinterpret_cast<const char*>(message)
                )
            );
//            if (std::strncmp(reinterpret_cast<const char*>(state_name), "01004", SQL_SQLSTATE_SIZE))
//                throw ...
        }
    }
    if (rc == SQL_ERROR)
    {
        throw stdac::database_exception("Unable to deallocate handle", rc);
    }
}

/*
 * Provider specific exceptions
 *
 * invalid_handle_exception
 */
invalid_handle_exception::invalid_handle_exception()
    : stdac::exception("Invalid handle")
{}

}
