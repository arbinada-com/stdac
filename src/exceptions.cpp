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
    : stdac::exception(strutils::format("Invalid connection string. {}", msg))
{}

invalid_connection_string_exception::invalid_connection_string_exception(const std::string& msg, const size_t pos)
    : stdac::exception(strutils::format("[Pos {}]: Invalid connection string. {}", pos, msg))
{}

/*
 * out_of_range_exception
 */
out_of_range_exception::out_of_range_exception(int64_t index, size_t size)
    : stdac::exception(strutils::format("Index {} is out of range. Size: {}", index, size))
{}

/*
 * connection_not_open_exception
 */
connection_not_open_exception::connection_not_open_exception()
    : stdac::exception("Connection is not open")
{}

/*
 * database_exception
 */
database_exception::database_exception(const std::string& msg, const int native_error)
    : stdac::exception(strutils::format("Error: {}\nNative error: {}", msg, native_error)),
      m_native_error(native_error)
{}

}
