/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>

 SDK reference: https://learn.microsoft.com/en-us/sql/connect/odbc/linux-mac/programming-guidelines
 Examples     : https://learn.microsoft.com/en-us/sql/connect/odbc/cpp-code-example-app-connect-access-sql-db
 */

#include "mssql_data_provider.hpp"
#include "utils/string_utils.hpp"

namespace stdac
{

/*
 * ODBC statement handler RAAI
 */
struct SQLStatementHandle
{
    SQLStatementHandle()
        : handle(NULL)
    {}
    ~SQLStatementHandle()
    {
        if (handle != NULL)
            SQLFreeStmt(handle, SQL_CLOSE);
    }
    SQLHSTMT handle;
};


/*
 * MS SQL Data provider implementation
 */
mssql_data_provider::mssql_data_provider(const connection_string_data& cs)
    : base_t(cs)
{}

mssql_data_provider::~mssql_data_provider()
{
    close();
}

void mssql_data_provider::open()
{
    if (SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &m_env) == SQL_ERROR)
    {
        throw stdac::database_exception("Unable to allocate an environment handle", SQL_ERROR);
    }
    // Register this as an application that expects 3.x behavior,
    // you must register something if you use SQLAllocHandle
    try_odbc_call(
        [&]() { return SQLSetEnvAttr(m_env, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, 0); },
        m_env,
        SQL_HANDLE_ENV
    );
    // Allocate a connection
    try_odbc_call(
        [&]() { return SQLAllocHandle(SQL_HANDLE_DBC, m_env, &m_dbc); },
        m_env,
        SQL_HANDLE_ENV
    );
    // Connect to the driver.  Use the connection string if supplied
    // on the input, otherwise let the driver manager prompt for input.
    std::string cs = m_cs.raw_value();
    try_odbc_call(
        [&]() { return SQLDriverConnect(m_dbc,
                                        NULL,
                                        reinterpret_cast<SQLCHAR*>(cs.data()), SQL_NTS,
                                        NULL, 0,
                                        NULL,
                                        SQL_DRIVER_COMPLETE);
        },
        m_dbc,
        SQL_HANDLE_DBC
    );
    m_connection_state = connection_state_t::cs_open;
}

void mssql_data_provider::close()
{
    if (m_env)
    {
        try_odbc_call(
            [&]() { return SQLFreeHandle(SQL_HANDLE_ENV, m_env); },
            m_env,
            SQL_HANDLE_ENV
        );
        m_env = NULL;
    }
    m_connection_state = connection_state_t::cs_closed;
}

void mssql_data_provider::execute(const std::string& cmd_text)
{
    SQLStatementHandle stmt;
    try_odbc_call(
        [&]() { return SQLAllocHandle(SQL_HANDLE_STMT, m_dbc, &stmt.handle); },
        m_dbc,
        SQL_HANDLE_DBC
    );
    char* sql = const_cast<char*>(cmd_text.data()); // To avoid string copy: std::string sql(cmd_text);
    try_odbc_call(
        [&]() { return SQLExecDirect(stmt.handle, reinterpret_cast<SQLCHAR*>(sql), SQL_NTS); },
        stmt.handle,
        SQL_HANDLE_STMT
    );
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
        throw stdac::database_exception("ODBC call error", rc);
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
