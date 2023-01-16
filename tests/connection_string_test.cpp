/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#include <gtest/gtest.h>
#include "stdac/connection_string.h"

namespace stdac::test
{

class ConnectionStringTest : public testing::Test

TEST_F(ConnectionStringTest, Initializations_MSSQL)
{
	stdac::connection_string cs("Provider = mssql");
	EXPECT_EQ(cs.provider(), data_provider_t::mssql);
	EXPECT_EQ(cs.server_port(), default_server_port(data_provider_t::mssql));
}

}