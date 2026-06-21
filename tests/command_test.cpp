/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#include <gtest/gtest.h>
#include "dac_fixture.hpp"
#include "stdac/command.hpp"
#include "stdac/string_utils.hpp"

using namespace std;

namespace stdac::test
{

class CommandFixture : public DacFixture
{
    typedef DacFixture base;
protected:
    const string table_name = "test_cmd";
protected:
    void RecreateTestTable()
    {
        connection cn(GetConnStrUser());
        string sql = strutl::format("DROP TABLE IF EXISTS {}", table_name);
        cn.open();
        cn.execute(sql);
        sql = strutl::format("CREATE TABLE {} (id int NOT NULL)", table_name);
        cn.execute(sql);
        
    }
protected:
    void TestExec()
    {
        DataWillBeChanged();
        RecreateTestTable();
        string sql = strutl::format("DELETE FROM {} WHERE 1 = 1", table_name);
        connection cn(GetConnStrUser());
        command cmd(cn, sql);
        cmd.exec();
    }

    void TestReader()
    {
        connection cn(GetConnStrUser());
        string sql = strutl::format("SELECT * FROM {}", table_name);
        command cmd(cn, sql);
        auto reader = cmd.execute_reader();
    }
};

/*
 * PostgreSQL
 */
class PostgreSQLCommandTest : public CommandFixture
{
    typedef CommandFixture base;
protected:
    void SetUp() override
    {
        m_data_provider_type = data_provider_t::postgresql;
        base::SetUp();
    }
};

TEST_F(PostgreSQLCommandTest, Exec) { TestExec(); }
TEST_F(PostgreSQLCommandTest, Reader) { TestReader(); }

/*
 * SQLServer
 */
class SQLServerCommandTest : public CommandFixture
{
    typedef CommandFixture base;
protected:
    void SetUp() override
    {
        m_data_provider_type = data_provider_t::sqlserver;
        base::SetUp();
    }
};

TEST_F(SQLServerCommandTest, Exec) { TestExec(); }
// TEST_F(SQLServerCommandTest, Reader) { TestReader("SELECT name FROM sys.databases"); }

}
