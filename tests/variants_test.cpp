/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#include <gtest/gtest.h>
#include "stdac/variants.hpp"

namespace stdac::test
{

using namespace std;

class VariantTest : public testing::Test
{

};

TEST(VariantTest, SwitchValueTypes)
{
    dbvariant v1 = true;

}

TEST(VariantTest, Bool)
{
    dbvariant v1 = true, v2 = false;
    EXPECT_TRUE(v1.as_bool());
    EXPECT_FALSE(v2.as_bool());
    v1 = 1; v2 = 0;
    EXPECT_TRUE(v1.as_bool());
    EXPECT_FALSE(v2.as_bool());
    v1 = static_cast<int64_t>(1); v2 = static_cast<int64_t>(0);
    EXPECT_TRUE(v1.as_bool());
    EXPECT_FALSE(v2.as_bool());
    v1 = 123.456;
    EXPECT_THROW(v1.as_bool(), bad_dbvariant_convertion);
    v1 = "true"; v2 = "FALSE";
    EXPECT_TRUE(v1.is_string());
    EXPECT_TRUE(v1.as_bool());
    EXPECT_TRUE(v2.is_string());
    EXPECT_FALSE(v2.as_bool());
    v1 = '?';
    EXPECT_THROW(v1.as_bool(), bad_dbvariant_convertion);
}

TEST(VariantTest, Integer)
{
    int v1 = 12345;
    int64_t v2 = 12345;
    dbvariant v = v1;
    EXPECT_EQ(v1, v.as_int());
    v = v2;
    EXPECT_EQ(v2, v.as_int());
}

}
