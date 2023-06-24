#include "stdac/exceptions.hpp"
#include "utils/string_utils.hpp"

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

invalid_connection_string_exception::invalid_connection_string_exception(const std::string& msg)
    : stdac::exception(strutils::format("Invalid connection string: {}", msg))
{}


}
