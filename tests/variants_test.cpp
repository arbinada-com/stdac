/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#include <gtest/gtest.h>
#include <limits>
#include "stdac/variants.hpp"

namespace stdac::test
{

using namespace std;

class VariantTest : public testing::Test
{

};

TEST_F(VariantTest, SwitchValueTypes)
{
    dbvariant v1 = true;
    dbvariant v2 = 123;
    EXPECT_EQ(v1.type(), dbvar_t::vt_bool);
    auto v2_type = v2.type();
    EXPECT_EQ(v2.type(), dbvar_t::vt_int);
    v1 = v2;
    EXPECT_EQ(v1.type(), v2_type);
}

TEST_F(VariantTest, Null)
{
    dbvariant v1;
    EXPECT_TRUE(v1.is_null());
    EXPECT_TRUE(v1 == dbnull());
//    EXPECT_TRUE(v1 != 0);
    dbvariant v2;
    EXPECT_TRUE(v2.is_null());
    EXPECT_TRUE(v2 == dbnull());
    EXPECT_TRUE(v1 == v2);
}

TEST_F(VariantTest, Bool)
{
    dbvariant v1 = true, v2 = false;
    EXPECT_EQ(v1.type(), dbvar_t::vt_bool);
    EXPECT_EQ(v2.type(), dbvar_t::vt_bool);
    EXPECT_TRUE(v1.as_bool());
    EXPECT_FALSE(v2.as_bool());
    v1 = 1; v2 = 0;
    EXPECT_TRUE(v1.as_bool());
    EXPECT_FALSE(v2.as_bool());
    v1 = static_cast<int64_t>(1); v2 = static_cast<int64_t>(0);
    EXPECT_NE(v1.type(), dbvar_t::vt_bool);
    EXPECT_NE(v2.type(), dbvar_t::vt_bool);
    EXPECT_TRUE(v1.as_bool());
    EXPECT_FALSE(v2.as_bool());
    v1 = 123.456;
    EXPECT_NE(v1.type(), dbvar_t::vt_bool);
    EXPECT_THROW(v1.as_bool(), bad_dbvariant_convertion);
    v1 = "true"; v2 = "FALSE";
    EXPECT_NE(v1.type(), dbvar_t::vt_bool);
    EXPECT_NE(v2.type(), dbvar_t::vt_bool);
    EXPECT_TRUE(v1.as_bool());
    EXPECT_FALSE(v2.as_bool());
    v1 = '?';
    EXPECT_NE(v1.type(), dbvar_t::vt_bool);
    EXPECT_THROW(v1.as_bool(), bad_dbvariant_convertion);
}

TEST_F(VariantTest, SmallInt)
{
    dbvariant v = std::numeric_limits<int16_t>::max();
    EXPECT_EQ(v.type(), dbvar_t::vt_smallint);
    EXPECT_TRUE(v.is_int_number());
    EXPECT_EQ(std::numeric_limits<int16_t>::max(), v.as_smallint());

    v = std::numeric_limits<int16_t>::min();
    EXPECT_EQ(v.type(), dbvar_t::vt_smallint);
    EXPECT_TRUE(v.is_int_number());
    EXPECT_EQ(std::numeric_limits<int16_t>::min(), v.as_smallint());

    v = static_cast<int16_t>(0);
    EXPECT_EQ(v.type(), dbvar_t::vt_smallint);
    EXPECT_TRUE(v.is_int_number());
    EXPECT_EQ(0, v.as_smallint());

    v = static_cast<int16_t>(12345);
    EXPECT_EQ(v.type(), dbvar_t::vt_smallint);
    EXPECT_TRUE(v.is_int_number());
    EXPECT_EQ(12345, v.as_smallint());

    v = static_cast<short>(-12345);
    EXPECT_EQ(v.type(), dbvar_t::vt_smallint);
    EXPECT_TRUE(v.is_int_number());
    EXPECT_EQ(-12345, v.as_smallint());
}

TEST_F(VariantTest, Integer)
{
    dbvariant v = std::numeric_limits<int32_t>::max();
    EXPECT_EQ(v.type(), dbvar_t::vt_int);
    EXPECT_TRUE(v.is_int_number());
    EXPECT_EQ(std::numeric_limits<int32_t>::max(), v.as_int());

    v = std::numeric_limits<int32_t>::min();
    EXPECT_EQ(v.type(), dbvar_t::vt_int);
    EXPECT_TRUE(v.is_int_number());
    EXPECT_EQ(std::numeric_limits<int32_t>::min(), v.as_int());

    v = 0;
    EXPECT_EQ(v.type(), dbvar_t::vt_int);
    EXPECT_TRUE(v.is_int_number());
    EXPECT_EQ(0, v.as_int());

    v = 12345;
    EXPECT_EQ(v.type(), dbvar_t::vt_int);
    EXPECT_TRUE(v.is_int_number());
    EXPECT_EQ(12345, v.as_int());

    v = -12345;
    EXPECT_EQ(v.type(), dbvar_t::vt_int);
    EXPECT_TRUE(v.is_int_number());
    EXPECT_EQ(-12345, v.as_int());
}

TEST_F(VariantTest, BigInt)
{
    dbvariant v = std::numeric_limits<int64_t>::max();
    EXPECT_EQ(v.type(), dbvar_t::vt_bigint);
    EXPECT_TRUE(v.is_int_number());
    EXPECT_EQ(std::numeric_limits<int64_t>::max(), v.as_bigint());

    v = std::numeric_limits<int64_t>::min();
    EXPECT_EQ(v.type(), dbvar_t::vt_bigint);
    EXPECT_TRUE(v.is_int_number());
    EXPECT_EQ(std::numeric_limits<int64_t>::min(), v.as_bigint());

    v = static_cast<int64_t>(0);
    EXPECT_EQ(v.type(), dbvar_t::vt_bigint);
    EXPECT_TRUE(v.is_int_number());
    EXPECT_EQ(0, v.as_bigint());

    v = static_cast<int64_t>(12345);
    EXPECT_EQ(v.type(), dbvar_t::vt_bigint);
    EXPECT_TRUE(v.is_int_number());
    EXPECT_EQ(12345, v.as_bigint());

    v = static_cast<long>(-12345);
    EXPECT_EQ(v.type(), dbvar_t::vt_bigint);
    EXPECT_TRUE(v.is_int_number());
    EXPECT_EQ(-12345, v.as_bigint());
}

}
