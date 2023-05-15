/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once

#include <exception>
#include <string>

namespace stdac
{

class exception : public std::exception
{
public:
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
};


class invalid_connection_string_exception : public stdac::exception
{
public:
    explicit invalid_connection_string_exception(const std::string& conn_str);
    invalid_connection_string_exception(const std::string& conn_str, const std::string& msg);
};

}
