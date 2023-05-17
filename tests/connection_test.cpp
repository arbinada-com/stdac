/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#include <gtest/gtest.h>
#include "dac_fixture.hpp"
#include "stdac/connection.hpp"
#include "data_providers.hpp"

using namespace std;

namespace stdac::test
{

class ConnectionFixture : public DacFixture
{
    typedef DacFixture base;
protected:
    void TestOpen()
    {

    }
};

/*
 * PostgreSQL
 */
class PostgreSQLConnectionTest : public ConnectionFixture
{
    typedef ConnectionFixture base;
protected:
    void SetUp() override
    {
        m_data_provider_type = data_provider_t::postgresql;
        base::SetUp();
    }
};

TEST_F(PostgreSQLConnectionTest, Open)
{
    TestOpen();
}


}
