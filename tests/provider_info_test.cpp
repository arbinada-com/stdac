/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#include <gtest/gtest.h>
#include "provider_info.h"

namespace stdac::test
{

using namespace std;

TEST(ProviderInfoTest, Init)
{
    string name = "SQLServer";
    EXPECT_EQ(provider_info(name).name(), name);
    wstring wname = L"SQLServer";
    EXPECT_EQ(provider_info(wname).name(), name);
}

}
