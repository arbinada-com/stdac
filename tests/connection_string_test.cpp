/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#include <gtest/gtest.h>
#include "connection_strings.hpp"

using namespace std;

namespace stdac::test
{

class ConnectionStringsTest : public testing::Test
{};

TEST_F(ConnectionStringsTest, Initializations_MSSQL)
{
	const string cs1 = "Provider = mssql";
	stdac::connection_string_parser cs(cs1);
	EXPECT_EQ(cs.provider(), data_provider_t::sqlserver);
	EXPECT_FALSE(cs.server_port().has_value());
}

}