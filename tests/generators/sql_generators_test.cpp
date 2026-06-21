/*
 ST DAC for C++
 (c) 2023-2026 Serguei Tarassov <serge@arbinada.com>
 */
#include "dac_fixture.hpp"
#include "stdac/metadata.hpp"
#include "stdac/code_generators.hpp"
#include "stdac/string_utils.hpp"

namespace stdac::test
{

using namespace std;

class SQLGeneratorTest : public DacFixtureBase
{
    typedef DacFixtureBase base;
protected:
    unique_ptr<meta::qualified_name> m_table_name;

    void SetUp() override
    {
        base::SetUp();
        m_table_name = std::make_unique<meta::qualified_name>("test", "table1");
    }

    void TestCreateTable(const string& expected_sql)
    {
        auto codegen = code_gen_factory::create_sql(m_data_provider_type);
        meta::table t1(*m_table_name);
        t1.create_column("id", meta::sql_type_t::st_int);
        t1.create_column("name", meta::sql_type_t::st_string);
        string sql = codegen->table_gen()->create_table(t1);
        EXPECT_EQ(sql, expected_sql) << sql;
    }

};

/*
 * SQL Server
 */
class SQLServerSQLGeneratorTest : public SQLGeneratorTest
{
    typedef SQLGeneratorTest base;
protected:
    void SetUp() override
    {
        m_data_provider_type = data_provider_t::sqlserver;
        base::SetUp();
    }
};

TEST_F(SQLServerSQLGeneratorTest, CreateTable) {
    auto expected_sql = strutl::format(
R"(CREATE TABLE [{}].[{}] (
    [id] INTEGER,
    [name] NVARCHAR(100)
))",
        m_table_name->schema_name(), m_table_name->object_name()
    );
    TestCreateTable(expected_sql);
}



}