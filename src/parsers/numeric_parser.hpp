/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once
#include <string>

namespace stdac::parsers {

class numeric_parser
{
public:
	enum class numeric_type
	{
		nt_unknown,
		nt_integer,
		nt_decimal,
		nt_float
	};
public:
	numeric_parser() = default;
	numeric_parser(const numeric_parser&) = delete;
	numeric_parser& operator =(const numeric_parser&) = delete;
	numeric_parser(numeric_parser&&) = delete;
	numeric_parser& operator =(numeric_parser&&) = delete;
public:
	bool sign_allowed() const { return m_sign_allowed; }
	void sign_allowed(const bool v) { m_sign_allowed = v; }
	bool read_string(const std::string& s);
	bool read_char(const char c);
	numeric_type type() const { return m_type; }
	numeric_type last_recognized_type() const { return m_last_recognized_type; }
	std::string value() const { return m_value; }
private:
	numeric_type m_type = numeric_type::nt_unknown;
	numeric_type m_last_recognized_type = numeric_type::nt_unknown;
	std::string m_value;
private:
	void accept_char(const char c);
private:
	int m_char_count = 0;
	int m_digit_count = 0;
	numeric_type m_accepting_type = numeric_type::nt_integer;
	bool m_sign_allowed = false;
};

bool is_number(const std::string& s);

}

