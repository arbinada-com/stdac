/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once

#define UNICODE

#include <memory>
#include <sql.h>
#include <sqlext.h>
#include "stdac/exceptions.hpp"
#include "data_provider_intf.hpp"
#include "utils/string_utils.hpp"


namespace stdac
{

using data_provider_func_t = std::function<RETCODE(void)>;


class mssql_data_provider : public data_provider
{
    typedef data_provider base_t;
public:
    explicit mssql_data_provider(const connection_string_data& cs);
    ~mssql_data_provider() override;
public: // data_provider interface
    void open() override;
    void close() override;
    void execute(const std::string& cmd_text) override;
public:
    static std::string make_connection_string(const connection_string_data& cs);
private:
    void deallocate_handle(SQLHANDLE& handle, SQLSMALLINT handle_type);
    void internal_close();
private:
    strings_t dump_messages(SQLHANDLE& handle, SQLSMALLINT handle_type, SQLINTEGER& last_native_error);
    RETCODE try_odbc_call(data_provider_func_t func, SQLHANDLE& handle, SQLSMALLINT handle_type);
private:
    SQLHENV m_env = NULL;
    SQLHDBC m_dbc = NULL;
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
