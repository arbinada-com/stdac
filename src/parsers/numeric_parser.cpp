/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#include "numeric_parser.hpp"

namespace stdac::parsers
{

/*
 * numeric_parser
 */
void numeric_parser::accept_char(const char c)
{
	m_char_count++;
	m_value += c;
}

bool numeric_parser::read_string(const std::string& s)
{
	for (char c : s)
	{
		if (!read_char(c))
		{
			m_type = numeric_type::nt_unknown;
			break;
		}
	}
	return m_type != numeric_type::nt_unknown;
}

bool numeric_parser::read_char(const char c)
{
	switch (c)
	{
	case '-':
	case '+':
		m_type = numeric_type::nt_unknown;
		if ((m_sign_allowed || m_accepting_type == numeric_type::nt_float) && m_char_count == 0)
			accept_char(c);
		else
			return false;
		break;
	case '.':
		if (m_accepting_type == numeric_type::nt_integer && m_digit_count > 0)
		{
			accept_char(c);
			m_accepting_type = numeric_type::nt_decimal;
			m_type = numeric_type::nt_unknown;
		}
		else
			return false;
		break;
	case '0':
	case '1':
	case '2':
	case '3':
	case '4':
	case '5':
	case '6':
	case '7':
	case '8':
	case '9':
		if (m_accepting_type == numeric_type::nt_integer && m_digit_count == 1 && m_value == "0")
		{
			m_type = numeric_type::nt_unknown;
			return false;
		}
		accept_char(c);
		m_digit_count++;
		m_type = m_accepting_type;
		break;
	case 'e':
	case 'E':
		if (m_accepting_type == numeric_type::nt_integer || m_accepting_type == numeric_type::nt_decimal)
		{
			accept_char(c);
			m_char_count = 0;
			m_digit_count = 0;
			m_type = numeric_type::nt_unknown;
			m_accepting_type = numeric_type::nt_float;
		}
		else
		{
			m_type = numeric_type::nt_unknown;
			return false;
		}
		break;
	default:
		return false;
	}
	if (m_type != numeric_type::nt_unknown)
		m_last_recognized_type = m_type;
	return true;
}


bool is_number(const std::string& s)
{
	numeric_parser parser;
	return parser.read_string(s);
}

}
