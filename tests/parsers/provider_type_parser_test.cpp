/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#include <gtest/gtest.h>
#include "parsers/provider_type_parser.hpp"

namespace stdac::test
{

using namespace std;

TEST(ProviderInfoTest, Init)
{
    provider_type_parser parser;
    string name = "SQLServer";
    EXPECT_EQ(parser.to_name(parser.parse(name)), name);
    wstring wname = L"SQLServer";
    EXPECT_EQ(parser.to_name(parser.parse(wname)), name);
}

}
