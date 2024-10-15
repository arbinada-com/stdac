/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>

 SDK reference: https://learn.microsoft.com/en-us/sql/connect/odbc/linux-mac/programming-guidelines
 Examples     : https://learn.microsoft.com/en-us/sql/connect/odbc/cpp-code-example-app-connect-access-sql-db
 */

#include "mssql_data_provider.hpp"
#include "utils/string_utils.hpp"

#include <locale>
#include <codecvt>

namespace stdac
{

using sqlwstr_t = std::vector<SQLWCHAR>;

std::wstring uc_to_wstring(const SQLWCHAR* uc, size_t len)
{
    if (uc == NULL || len <= 0)
        return std::wstring();
    std::wstring s;
    for (size_t i = 0; i < len && uc[i] != 0; ++i)
    {
        s += uc[i];
    }
    return s;
}

sqlwstr_t wstring_to_uc(const std::wstring& s)
{
    sqlwstr_t uc(s.size());
    for (size_t i = 0; i < s.size(); ++i)
    {
        uc[i] = s[i];
    }
    return uc;
}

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
    try
    {
        internal_close();
    }
    catch(...)
    {}
}

std::string mssql_data_provider::make_connection_string(const connection_string_data& cs)
{
    //Example:
    // Driver={ODBC Driver 18 for SQL Server};Server=myServerAddress;Database=myDataBase;UID=myUsername;PWD=myPassword;
    if (cs.driver_name().empty())
        throw stdac::invalid_connection_string_exception("Driver name not specified");
    std::string result = strutils::format(
        "Driver={{{}}};Server={};UID={};",
        cs.driver_name(),
        cs.server_name(),
        cs.user_name()
    );
    if (!cs.database().empty())
        result += strutils::format("Database={{{}}};", cs.database());
    else
        result += "Database=master;";
    if (!cs.is_trusted())
        result += strutils::format("PWD={};", cs.password());
    else
        throw stdac::not_implemented_exception("trusted connections");
    if (!cs.driver_specifics().empty())
        result += strutils::format("{};", cs.driver_specifics());
    return result;
}

void mssql_data_provider::open()
{
    if (SQLAllocEnv(&m_env) != SQL_SUCCESS)
    {
        throw stdac::database_exception("Unable to allocate an environment handle", SQL_ERROR);
    }
    // Register this as an application that expects 3.x behavior,
    // you must register something if you use SQLAllocHandle
    try_odbc_call(
        [&]() { return SQLSetEnvAttr(m_env, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3_80, SQL_IS_UINTEGER); },
        m_env,
        SQL_HANDLE_ENV
    );
    // Allocate a connection
    try_odbc_call(
        [&]() { return SQLAllocConnect(m_env, &m_dbc); },
        m_env,
        SQL_HANDLE_ENV
    );
    std::string cs = mssql_data_provider::make_connection_string(m_cs);
    sqlwstr_t wcs = wstring_to_uc(strcvt::utf8_to_wstring(cs));
    try_odbc_call(
        [&]() { return SQLDriverConnect(m_dbc, NULL, wcs.data(), SQL_NTSL, NULL, 0, NULL, SQL_DRIVER_NOPROMPT); },
        m_dbc,
        SQL_HANDLE_DBC
    );
    m_connection_state = connection_state_t::cs_open;
}

void mssql_data_provider::internal_close()
{
    try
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
    catch(...)
    {
        m_connection_state = connection_state_t::cs_error;
    }
}

void mssql_data_provider::close()
{
    internal_close();
}

void mssql_data_provider::execute(const std::string& cmd_text)
{
    connection_state_t_guard guard(m_connection_state, connection_state_t::cs_executing);
    SQLStatementHandle stmt;
    try_odbc_call(
        [&]() { return SQLAllocStmt(m_dbc, &stmt.handle); },
        m_dbc,
        SQL_HANDLE_DBC
    );
    sqlwstr_t wcmd = wstring_to_uc(strcvt::utf8_to_wstring(cmd_text));
    try_odbc_call(
        [&]() { return SQLExecDirect(stmt.handle, wcmd.data(), SQL_NTS); },
        stmt.handle,
        SQL_HANDLE_STMT
    );
}

void mssql_data_provider::try_odbc_call(data_provider_func_t func, SQLHANDLE& handle, SQLSMALLINT handle_type)
{
    const SQLSMALLINT MAX_MESSAGE_LEN = 1024;
    RETCODE rc = func();
    SQLINTEGER native_error = rc;
    std::string full_msg;
    if (!SQL_SUCCEEDED(rc))
    {
        if (rc == SQL_INVALID_HANDLE)
            throw stdac::invalid_handle_exception();
        SQLRETURN ret;
        do
        {
            SQLTCHAR    message[MAX_MESSAGE_LEN + 1] = { };
            SQLTCHAR    state_name[SQL_SQLSTATE_SIZE + 1] = { };
            SQLSMALLINT len;
            switch (handle_type)
            {
            case SQL_HANDLE_ENV:
            case SQL_HANDLE_DBC:
            case SQL_HANDLE_STMT:
                ret = SQLError(m_env, m_dbc, handle, state_name, &native_error, message, MAX_MESSAGE_LEN - 1, &len);
                break;
            default:
                throw stdac::exception(strutils::format("Unsupported SQLHANDLE type: {}", handle_type));
                break;
            }
            if (SQL_SUCCEEDED(ret))
            {
                std::string curr_msg = strutils::format(
                    "{} ({}): {})",
                    strcvt::wstring_to_utf8(uc_to_wstring(state_name, SQL_SQLSTATE_SIZE)),
                    native_error,
                    strcvt::wstring_to_utf8(uc_to_wstring(message, len))
                );
                full_msg += "\n" + curr_msg;
                m_on_message.process(curr_msg);
            }
        }
        while (ret == SQL_SUCCESS);
        throw stdac::database_exception(full_msg, native_error);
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
