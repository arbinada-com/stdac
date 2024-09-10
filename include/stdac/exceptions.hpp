/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once

#include <exception>
#include <string>

namespace stdac
{

class exception : public std::exception
{
public:
    exception() = delete;
	explicit exception(const std::string& msg);
public:
	const std::string& message() const { return m_msg; }
	const char* what() const noexcept override { return m_msg.c_str(); }
protected:
	std::string m_msg;
};


class not_implemented_exception : public stdac::exception
{
public:
	not_implemented_exception()
		: exception("Not implemented")
	{}
    not_implemented_exception(const std::string& msg)
        : exception("Not implemented: " + msg)
    {}
};


class invalid_connection_string_exception : public stdac::exception
{
public:
    explicit invalid_connection_string_exception(const std::string& msg);
    invalid_connection_string_exception(const std::string& msg, const size_t pos);
};


class out_of_range_exception : public stdac::exception
{
public:
    out_of_range_exception(int64_t index, size_t size);
};


class connection_not_open_exception : public stdac::exception
{
public:
    connection_not_open_exception();
};


class database_exception : public stdac::exception
{
public:
    database_exception(const std::string& msg, const int native_error = 0);
public:
protected:
    int m_native_error;
};

}
