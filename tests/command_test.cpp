/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#include <gtest/gtest.h>
#include "dac_fixture.hpp"
#include "stdac/command.hpp"
#include "utils/string_utils.hpp"

using namespace std;

namespace stdac::test
{

class CommandFixture : public DacFixture
{
    typedef DacFixture base;
protected:
    void TestExec()
    {
        DataWillBeChanged();
        connection cn(GetConnStrUser());
        string table_name = m_name_gen.GetUniqueTableName();
        string sql = strutils::format("CREATE TABLE {} (id int NOT NULL)", table_name);
        command cmd(cn, sql);
        cmd.exec();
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


}
