#include "stdac/exceptions.hpp"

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
    : stdac::exception("Invalid connection string: {}", msg)
{}


}
