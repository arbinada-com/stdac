/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#include <gtest/gtest.h>
#include "utils/string_utils.hpp"

using namespace std;

namespace stdac::test
{

class StringUtilsTest : public testing::Test
{};

TEST_F(StringUtilsTest, CharCase)
{
    EXPECT_EQ(strutils::to_lower("ABCDefGH"), "abcdefgh");
    EXPECT_EQ(strutils::to_lower('A'), 'a');
    EXPECT_EQ(strutils::to_upper("abCdeFgh"), "ABCDEFGH");
    EXPECT_EQ(strutils::to_upper('a'), 'A');
}

TEST_F(StringUtilsTest, Trim)
{
    EXPECT_EQ(strutils::ltrim("ABCD "), "ABCD ");
    EXPECT_EQ(strutils::ltrim("\t ABCD "), "ABCD ");
    EXPECT_EQ(strutils::rtrim(" ABCD"), " ABCD");
    EXPECT_EQ(strutils::rtrim(" ABCD \t"), " ABCD");
    EXPECT_EQ(strutils::trim(" ABCD \t"), "ABCD");
}

}
