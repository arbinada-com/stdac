/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#include <gtest/gtest.h>
#include "dac_fixture.hpp"
#include "stdac/connection.hpp"
#include "providers/data_provider_intf.hpp"
#include "parsers/provider_type_parser.hpp"

using namespace std;

namespace stdac::test
{

class ConnectionFixture : public DacFixture
{
    typedef DacFixture base;
protected:
    void TestOpen(bool as_admin)
    {
        string conn_str = as_admin ?
            m_conf.get_value(provider_type_parser::to_name(m_data_provider_type), "conn_str_admin").as_string()
            :
            m_conf.get_value(provider_type_parser::to_name(m_data_provider_type), "conn_str_user").as_string();
        connection cn(conn_str);
        cn.open();
        EXPECT_EQ(connection_state(cn.state()).to_string(), connection_state(connection_state_t::cs_open).to_string());
        cn.close();
        EXPECT_EQ(connection_state(cn.state()).to_string(), connection_state(connection_state_t::cs_closed).to_string());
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

TEST_F(PostgreSQLConnectionTest, OpenAsAdmin) { TestOpen(true); }
TEST_F(PostgreSQLConnectionTest, OpenAsUser) { TestOpen(false); }


}
