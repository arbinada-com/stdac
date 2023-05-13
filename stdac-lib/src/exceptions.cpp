#include "stdac/exceptions.hpp"
#include "fmt/format.h"

namespace stdac
{

/*
 * exception
 */
exception::exception(const std::string& msg)
    : m_msg(msg)
{}

/*
 * invalid_connection_string_exception
 */
invalid_connection_string_exception::invalid_connection_string_exception(const std::string& conn_str)
    : invalid_connection_string_exception(conn_str, "")
{}

invalid_connection_string_exception::invalid_connection_string_exception(const std::string& conn_str, const std::string& msg)
    : stdac::exception(fmt::format("Invalid connection string: {}\n{}", msg, conn_str))
{}


}
