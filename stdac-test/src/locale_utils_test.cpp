/*
 ST DAC for C++
 (c) 2021 Serguei Tarassov (see license)
 */
#include "locale_utils_test.h"
#include "stdac/src/utils/locale_utils.h"

namespace stdac::test
{

TEST_F(LocaleUtilsTest, Utf8Cvt)
{
    EXPECT_EQ(utf8cvt().to_utf16(Str01_utf8), Str01_utf16);
    EXPECT_EQ(utf16cvt().to_utf8(Str01_utf16), Str01_utf8);

    EXPECT_EQ(utf8cvt().to_utf16w(Str01_utf8), Str01_utf16_w);
    EXPECT_EQ(utf16cvt().to_utf8(Str01_utf16_w), Str01_utf8);
}

}
