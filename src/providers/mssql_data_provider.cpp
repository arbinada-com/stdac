/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>

 SDK reference: https://learn.microsoft.com/en-us/sql/connect/odbc/linux-mac/programming-guidelines
 Examples     : https://learn.microsoft.com/en-us/sql/connect/odbc/cpp-code-example-app-connect-access-sql-db
 */

#include "mssql_data_provider.hpp"

#include <locale>
#include <codecvt>

namespace stdac
{

using sqlwstr_t = std::vector<SQLTCHAR>;

std::wstring uc_to_wstring(const SQLTCHAR* uc, size_t len)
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
    sqlwstr_t uc(s.size() + 1);
    for (size_t i = 0; i < s.size(); ++i)
    {
        uc[i] = s[i];
    }
    uc.push_back(0);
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
            SQLFreeStmt(handle, SQL_DROP);
        handle = NULL;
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
    std::string result = strutl::format(
        "Driver={{{}}};Server={};UID={};",
        cs.driver_name(),
        cs.server_name(),
        cs.user_name()
    );
    if (!cs.database().empty())
        result += strutl::format("Database={{{}}};", cs.database());
    else
        result += "Database=master;";
    if (!cs.is_trusted())
        result += strutl::format("PWD={};", cs.password());
    else
        throw stdac::not_implemented_exception("trusted connections");
    if (!cs.driver_specifics().empty())
        result += strutl::format("{};", cs.driver_specifics());
    return result;
}

void mssql_data_provider::open()
{
    if (SQLAllocHandle(SQL_HANDLE_ENV, NULL, &m_env) != SQL_SUCCESS)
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
        [&]() { return SQLAllocHandle(SQL_HANDLE_DBC, m_env, &m_dbc); },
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
        if (m_dbc)
        {
            SQLFreeConnect(m_dbc);
            m_dbc = NULL;
        }
        if (m_env)
        {
           SQLFreeEnv(m_env);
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
        [&]() { return SQLAllocHandle(SQL_HANDLE_STMT, m_dbc, &(stmt.handle)); },
        m_dbc,
        SQL_HANDLE_DBC
    );
    sqlwstr_t wcmd = wstring_to_uc(strcvt::utf8_to_wstring(cmd_text));
//    try_odbc_call(
//        [&]() { return SQLPrepare(stmt.handle, wcmd.data(), SQL_NTS); },
//        stmt.handle,
//        SQL_HANDLE_STMT
//    );
//    SQLRETURN ret = try_odbc_call(
//        [&]() { return SQLExecute(stmt.handle); },
//        stmt.handle,
//        SQL_HANDLE_STMT
//    );
    SQLINTEGER last_native_error;
    RETCODE ret = SQLExecDirect(stmt.handle, wcmd.data(), SQL_NTS);
    switch (ret)
    {
    case SQL_NO_DATA:
        break;
    case SQL_SUCCESS_WITH_INFO:
        dump_messages(ret, stmt.handle, SQL_HANDLE_STMT, last_native_error);
        break;
    case SQL_SUCCESS:
        // Fill dataset here
        break;
    case SQL_ERROR:
    {
        strings_t messages = dump_messages(ret, stmt.handle, SQL_HANDLE_STMT, last_native_error);
        throw stdac::database_exception(strutl::join(messages, "\n"), last_native_error);
    }
    default:
        throw stdac::database_exception(strutl::format("Unexpected return code {}", ret), -1);
    }
}

#define RC_NOTSUCCESSFUL(rc) ((rc) != SQL_SUCCESS && (rc) != SQL_SUCCESS_WITH_INFO)
#define RC_SUCCESSFUL(rc) ((rc) == SQL_SUCCESS || (rc) == SQL_SUCCESS_WITH_INFO)
#define tsizeof(szBuff)		sizeof(szBuff)/sizeof(TCHAR)

strings_t mssql_data_provider::dump_messages(RETCODE ret_code, SQLHANDLE& handle, SQLSMALLINT handle_type, SQLINTEGER& last_native_error)
{
    if (ret_code == SQL_INVALID_HANDLE)
        throw stdac::invalid_handle_exception();
    SQLWCHAR message[SQL_MAX_MESSAGE_LENGTH] = {};
    SQLWCHAR state_name[SQL_SQLSTATE_SIZE] = {};
    SQLINTEGER native_error;
    SQLSMALLINT len;
    std::vector<std::string> messages;
    auto append_msg = [&]() {
        std::string curr_msg = strutl::format(
                "{} ({}): {})",
                strcvt::wstring_to_utf8(uc_to_wstring(state_name, SQL_SQLSTATE_SIZE)),
                native_error,
                strcvt::wstring_to_utf8(uc_to_wstring(message, len))
        );
        m_on_message.process(curr_msg);
        messages.push_back(std::move(curr_msg));
    };
    /*
    constexpr SQLSMALLINT MSG_LENGTH = MAX_MESSAGE_LEN / sizeof(message[0]);
    SQLSMALLINT iRec = 0;
    RETCODE rcErr = SQL_SUCCESS;
    rcErr = SQLGetDiagRec(handle_type, handle, iRec, state_name, &native_error, message, tsizeof(message), &len);
    if (RC_NOTSUCCESSFUL(rcErr))
    {
        // Look for all errors on each ODBC handle
        rcErr = SQLError(m_env, m_dbc, handle, state_name, &native_error, message, MSG_LENGTH, &len);
    }
    if (RC_SUCCESSFUL(rcErr))
        append_msg();
    while (RC_SUCCESSFUL(rcErr))
    {
        rcErr = SQLGetDiagRec(handle_type, handle, ++iRec, state_name, &native_error, message, tsizeof(message), &len);
        if (RC_NOTSUCCESSFUL(rcErr))
        {
            // Look for all errors on each ODBC handle
            rcErr = SQLError(NULL, m_dbc, NULL, state_name, &native_error, message, MSG_LENGTH, &len);
        }
        if (RC_SUCCESSFUL(rcErr))
            append_msg();
    }
    */

    SQLSMALLINT iRec = 0;
    RETCODE rc = SQL_SUCCESS;
    SQLLEN numRecs = 0;
    SQLGetDiagField(SQL_HANDLE_STMT, handle, 0, SQL_DIAG_NUMBER, &numRecs, 0, 0);
    SQLSMALLINT i = 1;
    while (i <= numRecs && (rc = SQLGetDiagRec(handle_type, handle, i, state_name, &native_error, message, SQL_MAX_MESSAGE_LENGTH, &len)) != SQL_NO_DATA)
    {
        append_msg();
        i++;
    }
//    rc = SQLGetDiagRecW(handle_type, handle, iRec, state_name, &native_error, message, tsizeof(message), &len);
//    if (RC_SUCCESSFUL(rc))
//        append_msg();
//    else
//        rc = SQLGetDiagRecW(SQL_HANDLE_DBC, m_dbc, iRec, state_name, &native_error, message, tsizeof(message), &len);
//    rc = SQLError(m_env, m_dbc, handle, state_name, &native_error, message, MAX_MESSAGE_LEN / sizeof(message[0]), &len);
//    if (RC_SUCCESSFUL(rc))
//        append_msg();
    /*
    if (handle_type == SQL_HANDLE_STMT && handle)
    {
        rc = SQLError(m_env, m_dbc, handle, state_name, &native_error, message, MAX_MESSAGE_LEN, &len);
        if (rc == SQL_SUCCESS)
        {
            append_msg();
        }
    }
    if (m_dbc)
    {
        while (SQLError(m_env, m_dbc, 0, state_name, &native_error, message, MAX_MESSAGE_LEN, &len) == SQL_SUCCESS)
        {
            append_msg();
        }
    }
    if (m_env)
    {
        while (SQLError(m_env, 0, 0, state_name, &native_error, message, MAX_MESSAGE_LEN, &len) == SQL_SUCCESS)
        {
            append_msg();
        }
    }
*/
    last_native_error = native_error;
    return messages;
}

RETCODE mssql_data_provider::try_odbc_call(data_provider_func_t func, SQLHANDLE& handle, SQLSMALLINT handle_type)
{
    strings_t messages;
    bool has_error = false;
    SQLRETURN rc = func();
    SQLINTEGER native_error = rc;
    switch (handle_type)
    {
    case SQL_HANDLE_ENV:
    case SQL_HANDLE_DBC:
        if (!SQL_SUCCEEDED(rc))
        {
            has_error = true;
            messages = dump_messages(rc, handle, handle_type, native_error);
        }
        break;
    case SQL_HANDLE_STMT:
        if (rc != SQL_NO_DATA)
        {
            if (rc == SQL_SUCCESS_WITH_INFO)
            {
                dump_messages(rc, handle, handle_type, native_error);
            }
            else if (rc != SQL_SUCCESS)
            {
                has_error = true;
                messages = dump_messages(rc, handle, handle_type, native_error);
            }
        }
        break;
    default:
        throw stdac::exception(strutl::format("Unsupported SQLHANDLE type: {}", handle_type));
        break;
    }
    if (has_error)
        throw stdac::database_exception(strutl::join(messages, "\n"), native_error);
    return rc;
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
