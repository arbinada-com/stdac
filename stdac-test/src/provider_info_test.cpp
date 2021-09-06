/*
 ST DAC for C++
 (c) 2021 Serguei Tarassov (see license)
 */
#include <gtest/gtest.h>
#include "stdac/include/provider_info.h"

namespace stdac::test
{

using namespace std;

TEST(ProviderInfoTest, Init)
{
    string name = "SQLServer";
    EXPECT_EQ(provider_info(name).name(), name);
}

}
