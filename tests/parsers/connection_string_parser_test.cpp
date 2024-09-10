/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#include <gtest/gtest.h>
#include "parsers/connection_string_parser.hpp"

using namespace std;

namespace stdac::test
{

class ConnectionStringsTest : public testing::Test
{};

TEST_F(ConnectionStringsTest, Initializations_Common)
{
    const string cs1 = "Provider=postgres; Server=my_host; Port=1234; Connection Timeout = 234";
    auto cs = connection_string_parser().parse(cs1);
    EXPECT_EQ(cs.provider_type(), data_provider_t::postgresql);
    EXPECT_EQ(cs.server_name(), "my_host");
    EXPECT_TRUE(cs.server_port().has_value());
    EXPECT_EQ(cs.server_port(), 1234);
    EXPECT_EQ(cs.connect_timeout_sec(), 234);
}

TEST_F(ConnectionStringsTest, Initializations_CommonPool)
{
    const string cs1 = "Provider=postgres; Server=my_host; Max Pool Size=100; Min Pool Size = 10";
    auto cs = connection_string_parser().parse(cs1);
    EXPECT_EQ(cs.provider_type(), data_provider_t::postgresql);
    EXPECT_EQ(cs.server_name(), "my_host");
    EXPECT_EQ(cs.max_pool_size(), 100);
    EXPECT_EQ(cs.min_pool_size(), 10);
}

TEST_F(ConnectionStringsTest, Initializations_DriverSpecifics)
{
    const string cs1 = "Provider=postgres; DriverSpecifics= {Param1 = yes; Param2=123} ; Server=my_host;";
                      //0---------10--------20--------30--------40--------50--------60--------70--------80
    auto cs = connection_string_parser().parse(cs1);
    EXPECT_EQ(cs.provider_type(), data_provider_t::postgresql);
    EXPECT_EQ(cs.server_name(), "my_host");
    EXPECT_EQ(cs.driver_specifics(), "Param1 = yes; Param2=123");
}

TEST_F(ConnectionStringsTest, Initializations_MSSQL)
{
    const string cs1 = "Provider = mssql; Driver = ODBC Driver 17 for SQL Server";
    auto cs = connection_string_parser().parse(cs1);
    EXPECT_EQ(cs.driver_name(), "ODBC Driver 17 for SQL Server");
    EXPECT_EQ(cs.provider_type(), data_provider_t::sqlserver);
	EXPECT_FALSE(cs.server_port().has_value());
}

}
