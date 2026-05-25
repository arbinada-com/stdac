/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#include <gtest/gtest.h>
#include "dac_fixture.hpp"
#include "stdac/connection.hpp"
#include "providers/data_provider_intf.hpp"
#include "parsers/provider_type_parser.hpp"
#include "stdac/string_utils.hpp"

using namespace std;

namespace stdac::test
{

class ConnectionFixture : public DacFixture
{
    typedef DacFixture base;
protected:
    void TestOpen(bool as_admin)
    {
        string conn_str = as_admin ? GetConnStrAdmin() : GetConnStrUser();
        connection cn(conn_str);
        cn.open();
        EXPECT_EQ(connection_state(cn.state()).to_string(), connection_state(connection_state_t::cs_open).to_string());
        cn.close();
        EXPECT_EQ(connection_state(cn.state()).to_string(), connection_state(connection_state_t::cs_closed).to_string());
    }

    void TestExec()
    {
        DataWillBeChanged();
        connection cn(GetConnStrUser());
        cn.open();
        string table_name = m_name_gen.GetUniqueTableName();
        string sql = strutl::format("CREATE TABLE {} (id int NOT NULL)", table_name);
        cn.execute(sql);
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
TEST_F(PostgreSQLConnectionTest, Exec) { TestExec(); }

/*
 * MySQL
 */
class MySQLConnectionTest : public ConnectionFixture
{
    typedef ConnectionFixture base;
protected:
    void SetUp() override
    {
        m_data_provider_type = data_provider_t::mysql;
        base::SetUp();
    }
};

TEST_F(MySQLConnectionTest, OpenAsAdmin) { TestOpen(true); }
TEST_F(MySQLConnectionTest, OpenAsUser) { TestOpen(false); }
TEST_F(MySQLConnectionTest, Exec) { TestExec(); }

/*
 * SQL Server
 */
class SQLServerConnectionTest : public ConnectionFixture
{
    typedef ConnectionFixture base;
protected:
    void SetUp() override
    {
        m_data_provider_type = data_provider_t::sqlserver;
        base::SetUp();
    }
};

TEST_F(SQLServerConnectionTest, OpenAsAdmin) { TestOpen(true); }
TEST_F(SQLServerConnectionTest, OpenAsUser) { TestOpen(false); }
TEST_F(SQLServerConnectionTest, Exec) { TestExec(); }

}
