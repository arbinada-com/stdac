/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once

#include <memory>
#include "stdac/exceptions.hpp"
#include "data_provider_intf.hpp"
#include "utils/string_utils.hpp"

#include <sqlfront.h>
#include <sqldb.h>

namespace stdac
{

using data_provider_func_t = std::function<RETCODE(void)>;


class mssql_data_provider : public data_provider
{
    using on_message_event_t = data_provider_event<void, const std::string&>;
    using base_t = data_provider ;
public:
    explicit mssql_data_provider(const connection_string_data& cs);
    ~mssql_data_provider() override;
public: // data_provider interface
    void open() override;
    void close() override;
    void execute(const std::string& cmd_text) override;
private:
    void internal_close();
private:
    DBPROCESS* m_conn = NULL;
// Message handling
public:
    static on_message_event_t& on_message() { return m_on_message; }
    static on_message_event_t& on_error()   { return m_on_error; }
private:
    static int msg_handler(DBPROCESS* dbproc, DBINT msgno, int msgstate, int severity, char* msgtext, char* srvname, char* procname, int line);
    static int err_handler(DBPROCESS* dbproc, int severity, int dberr, int oserr, char* dberrstr, char* oserrstr);
    static on_message_event_t m_on_message;
    static on_message_event_t m_on_error;
};

/*
 * Provider specific exceptions
 */
class invalid_handle_exception : public stdac::exception
{
public:
    invalid_handle_exception();
};

}
