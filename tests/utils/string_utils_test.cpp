/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#include <gtest/gtest.h>
#include "stdac/string_utils.hpp"

using namespace std;

namespace stdac::test
{

class StringUtilsTest : public testing::Test
{};

class StringConvertorTest : public testing::Test
{};


TEST_F(StringUtilsTest, CharCase)
{
    EXPECT_EQ(strutl::to_lower("ABCDefGH"), "abcdefgh");
    EXPECT_EQ(strutl::to_lower('A'), 'a');
    EXPECT_EQ(strutl::to_upper("abCdeFgh"), "ABCDEFGH");
    EXPECT_EQ(strutl::to_upper('a'), 'A');
}

TEST_F(StringUtilsTest, Trim)
{
    EXPECT_EQ(strutl::ltrim("ABCD "), "ABCD ");
    EXPECT_EQ(strutl::ltrim("\t ABCD "), "ABCD ");
    EXPECT_EQ(strutl::rtrim(" ABCD"), " ABCD");
    EXPECT_EQ(strutl::rtrim(" ABCD \t"), " ABCD");
    EXPECT_EQ(strutl::trim(" ABCD \t"), "ABCD");
}

TEST_F(StringUtilsTest, Join)
{
    strings_t msgs = { "One", "Two", "Three"};
    EXPECT_EQ(strutl::join(msgs, "$$"), "One$$Two$$Three");
}


TEST_F(StringConvertorTest, Uft8to16)
{
    EXPECT_EQ(strcvt::wstring_to_utf8(strcvt::utf8_to_wstring("AéBèCçDà")), "AéBèCçDà");
    EXPECT_EQ(strcvt::utf8_to_wstring("CREATE LOGIN stdac_test WITH PASSWORD='Pa$$Word'"), L"CREATE LOGIN stdac_test WITH PASSWORD='Pa$$Word'");
    wstring s = strcvt::utf8_to_wstring("CREATE LOGIN stdac_test WITH PASSWORD='Pa$$Word-éèàç-это пароль'");
    for (const wchar_t c : s)
    {
        EXPECT_EQ(c, c & 0x0000FFFF);
    }
}

}
