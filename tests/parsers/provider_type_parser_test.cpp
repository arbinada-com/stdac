/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#include <gtest/gtest.h>
#include "parsers/provider_type_parser.hpp"

namespace stdac::test
{

using namespace std;

TEST(ProviderTypePatser, Parse)
{
    provider_type_parser parser;
    EXPECT_EQ(parser.parse("mssql"), data_provider_t::sqlserver);
    EXPECT_EQ(parser.parse("sql server"), data_provider_t::sqlserver);
    EXPECT_EQ(parser.parse("sqlserver"), data_provider_t::sqlserver);
    EXPECT_EQ(parser.parse("postgres"), data_provider_t::postgresql);
    EXPECT_EQ(parser.parse("postgresql"), data_provider_t::postgresql);
}

TEST(ProviderTypePatser, FromToName)
{
    provider_type_parser parser;
    string name = "SQLServer";
    EXPECT_EQ(parser.to_name(parser.parse(name)), name);
    wstring wname = L"SQLServer";
    EXPECT_EQ(parser.to_name(parser.parse(wname)), name);
}

TEST(ProviderTypePatser, ParseError)
{
    provider_type_parser parser;
    EXPECT_EQ(parser.parse("MyFineDBMS"), data_provider_t::unknown);
}

}
