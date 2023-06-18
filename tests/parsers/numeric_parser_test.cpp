#include <gtest/gtest.h>
#include "parsers/numeric_parser.hpp"

namespace stdac::test {

using namespace std;
using namespace stdac::parsers;
using nt = numeric_parser::numeric_type;

class NumericParserTest : public testing::Test
{
protected:
    void Check(const string& text, nt expected_type)
    {
        numeric_parser parser;
		parser.sign_allowed(m_sign_allowed);
		for (char c : text) {
			EXPECT_TRUE(parser.read_char(c));
		}
		EXPECT_EQ(parser.type(), expected_type) << text;
		EXPECT_EQ(parser.last_recognized_type(), expected_type) << text;
		EXPECT_EQ(parser.value(), text);
	}

    void CheckError(const string text, nt expected_last_recognized_type)
    {
		numeric_parser parser;
		parser.sign_allowed(m_sign_allowed);
        for (char c : text)
        {
			if (!parser.read_char(c))
				break;
		}
		EXPECT_EQ(parser.type(), nt::nt_unknown) << text;
		numeric_parser parser2;
		parser2.sign_allowed(m_sign_allowed);
		EXPECT_FALSE(parser2.read_string(text)) << text;
		EXPECT_EQ(parser2.type(), nt::nt_unknown) << text;
		EXPECT_EQ(parser.last_recognized_type(), expected_last_recognized_type) << text;
	}
protected:
	bool m_sign_allowed = false;
};

TEST_F(NumericParserTest, ValidNumbers_NoSign)
{
	m_sign_allowed = false;
	for (int i = 0; i < 2; i++) {
		Check("12345", nt::nt_integer);
		Check("123.456", nt::nt_decimal);
		Check("1.23456E10", nt::nt_float);
		Check("1.23456e10", nt::nt_float);
		Check("1.23456E+10", nt::nt_float);
		Check("1.23456e+10", nt::nt_float);
		Check("1.23456E-10", nt::nt_float);
		Check("1.23456e-10", nt::nt_float);
		Check("0", nt::nt_integer);
		Check("0.0", nt::nt_decimal);
		Check("0.0e0", nt::nt_float);
		m_sign_allowed = true;
	}
}

TEST_F(NumericParserTest, ValidNumbers_WithSign)
{
    m_sign_allowed = true;
	Check("-12345", nt::nt_integer);
	Check("+12345", nt::nt_integer);
	Check("-123.456", nt::nt_decimal);
	Check("+123.456", nt::nt_decimal);
	Check("-1.23456E10", nt::nt_float);
	Check("+1.23456E10", nt::nt_float);
	Check("-1.23456e10", nt::nt_float);
	Check("+1.23456e10", nt::nt_float);
	Check("-1.23456E-10", nt::nt_float);
	Check("+1.23456E-10", nt::nt_float);
	Check("-1.23456e-10", nt::nt_float);
	Check("+1.23456e-10", nt::nt_float);
	Check("-0", nt::nt_integer);
	Check("+0", nt::nt_integer);
	Check("-0.0", nt::nt_decimal);
	Check("+0.0", nt::nt_decimal);
	Check("-0.0e-0", nt::nt_float);
	Check("+0.0e-0", nt::nt_float);
}

TEST_F(NumericParserTest, Errors)
{
	m_sign_allowed = true;
	CheckError("-", nt::nt_unknown);
	m_sign_allowed = false;
	CheckError("-12345", nt::nt_unknown);
	CheckError("-123.456", nt::nt_unknown);
	CheckError("-1.23456E10", nt::nt_unknown);
	CheckError("-1.23456e10", nt::nt_unknown);
	CheckError("-1.23456E-10", nt::nt_unknown);
	CheckError("-1.23456e-10", nt::nt_unknown);
	CheckError("-4.54557e+18", nt::nt_unknown);
	CheckError("-0", nt::nt_unknown);
	CheckError("-0.0", nt::nt_unknown);
	CheckError("-0.0e-0", nt::nt_unknown);
	CheckError("+", nt::nt_unknown);
	CheckError("-.", nt::nt_unknown);
	CheckError("123.", nt::nt_integer);
	CheckError("123.\"", nt::nt_integer);
	CheckError("123.n", nt::nt_integer);
	CheckError("1e", nt::nt_integer);
	CheckError("1E+", nt::nt_integer);
	CheckError("1e-", nt::nt_integer);
	CheckError("1e+", nt::nt_integer);
	CheckError("00", nt::nt_integer);
	CheckError("09", nt::nt_integer);
	CheckError("1.23+E3", nt::nt_decimal);
	CheckError("1.23-E3", nt::nt_decimal);
	CheckError("123+", nt::nt_integer);
}

}
