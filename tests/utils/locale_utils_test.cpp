/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#include "locale_utils_test.hpp"
#include "utils/locale_utils.hpp"

namespace stdac::test
{

TEST_F(LocaleUtilsTest, Utf8Cvt)
{
    EXPECT_EQ(utf8cvt().to_utf16(Str01_utf8), Str01_utf16);
    EXPECT_EQ(utf8cvt().to_utf16w(Str01_utf8), Str01_utf16_w);
}

TEST_F(LocaleUtilsTest, Utf16Cvt)
{
    EXPECT_EQ(utf16cvt().to_utf8(Str01_utf16), Str01_utf8);
    EXPECT_EQ(utf16cvt().to_utf8(Str01_utf16_w), Str01_utf8);
    EXPECT_EQ(utf16cvt().to_lower(Str06_utf16_cp1251_upper), Str06_utf16_cp1251_lower);
    EXPECT_EQ(utf16cvt().to_upper(Str06_utf16_cp1251_lower), Str06_utf16_cp1251_upper);
    EXPECT_EQ(utf16cvt().to_lower(Str06_utf16_cp1252_upper), Str06_utf16_cp1252_lower);
    EXPECT_EQ(utf16cvt().to_upper(Str06_utf16_cp1252_lower), Str06_utf16_cp1252_upper);
}

}
