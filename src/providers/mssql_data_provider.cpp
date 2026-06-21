/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>

 SDK reference: https://learn.microsoft.com/en-us/sql/connect/odbc/linux-mac/programming-guidelines
 Examples     : https://learn.microsoft.com/en-us/sql/connect/odbc/cpp-code-example-app-connect-access-sql-db
 */

#include "mssql_data_provider.hpp"
#include "common/common.hpp"

#include <locale>
#include <codecvt>

namespace stdac
{

/*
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
*/

/*
 * Statement handler RAAI
 */
//struct SQLStatementHandle
//{
//    SQLStatementHandle()
//        : handle(NULL)
//    {}
//    ~SQLStatementHandle()
//    {
//        if (handle != NULL)
//            SQLFreeStmt(handle, SQL_DROP);
//        handle = NULL;
//    }
//    SQLHSTMT handle;
//};
/*
 * Login RAAI
 */
struct loginrec_guard
{
    loginrec_guard(LOGINREC* loginrec)
        : m_loginrec(loginrec)
    {}
    ~loginrec_guard()
    {
        if (m_loginrec)
            dbfreelogin(m_loginrec);
    }
    LOGINREC* rec() const { return m_loginrec; }
private:
    LOGINREC* m_loginrec = NULL;
};


/*
 * MS SQL Data provider implementation
 */
mssql_data_provider::on_message_event_t mssql_data_provider::m_on_message;
mssql_data_provider::on_message_event_t mssql_data_provider::m_on_error;

mssql_data_provider::mssql_data_provider(const connection_string_data& cs)
    : base_t(cs)
{
    if (dbinit() != SUCCEED)
        throw stdac::exception("dbinit failed. Cannot allocate an array of TDS_MAX_CONN TDSSOCKET pointers");
    dberrhandle(err_handler);
    dbmsghandle(msg_handler);
}

mssql_data_provider::~mssql_data_provider()
{
    try
    {
        internal_close();
    }
    catch(...)
    {}
    dbexit();
}

int mssql_data_provider::msg_handler(DBPROCESS* dbproc, DBINT msgno, int msgstate, int severity, char* msgtext, char* srvname, char* procname, int line)
{
    ignore_param(dbproc);
    std::string msg = strutl::format("{}. State {}. Severity {}. {}", msgno, msgstate, severity, msgtext);
    if (srvname)
        msg += strutl::format("\nServer: {}", srvname);
    if (procname)
        msg += strutl::format("\nProcedure: {}, line {}", procname, line);
    m_on_message.process(msg);
    return 0;
}

int mssql_data_provider::err_handler(DBPROCESS* dbproc, int severity, int dberr, int oserr, char* dberrstr, char* oserrstr)
{
    // For server messages, cancel the query and rely on the
    // message handler to spew the appropriate error messages out.
    if (dberr == SYBESMSG)
        return INT_CANCEL;
    // If the dbprocess is dead or the dbproc is a NULL pointer and
    // we are not in the middle of logging in, then we need to exit.
    // We can't do anything from here on out anyway
    if ((dbproc == NULL) || DBDEAD(dbproc))
    {
        if (dberr != SYBECOFL)
        {
            throw stdac::database_exception(strutl::format("DB process is not alive. Error! {} ({}) arrived", dberr, dberrstr), 255);
        }
    }
    std::string msg = strutl::format("Error: {}. Severity {}. {}", dberr, severity, dberrstr);
    if (oserrstr)
        msg += strutl::format("\nOS error: {}. {}", oserr, oserrstr);
    if (m_on_message.is_set())
        m_on_message.process(msg);
    else
        throw stdac::database_exception(msg, dberr);
    return INT_CANCEL;
}

void mssql_data_provider::open()
{
    loginrec_guard login(dblogin());
    DBSETLUSER(login.rec(), m_cs.user_name().c_str());
    DBSETLPWD(login.rec(), m_cs.password().c_str());
//	DBSETLAPP(login.rec(), m_cs.app_name());

    m_conn = dbopen(login.rec(), m_cs.server_name().c_str());
    if (!m_cs.database().empty())
    {
        dbuse(m_conn, m_cs.database().c_str());
    }
    m_connection_state = connection_state_t::cs_open;
}

void mssql_data_provider::internal_close()
{
    if (m_conn)
    {
        dbclose(m_conn);
        m_conn = NULL;
    }
    m_connection_state = connection_state_t::cs_closed;
}

void mssql_data_provider::close()
{
    internal_close();
}

void mssql_data_provider::execute(const std::string& cmd_text)
{
    connection_state_t_guard guard(m_connection_state, connection_state_t::cs_executing);
    RETCODE erc = dbcmd(m_conn, cmd_text.c_str());
    if (erc != SUCCEED)
        throw stdac::exception(strutl::format("Could not write \"{}\" to dbcmd", cmd_text));
    dbsqlexec(m_conn);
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
