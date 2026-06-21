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
        t1.create_column("id",            meta::sql_type_t::st_int, false);
        t1.create_column("bigint_col",    meta::sql_type_t::st_bigint);
        t1.create_column("blob_col",      meta::sql_type_t::st_blob);
        t1.create_column("bool_col",      meta::sql_type_t::st_bool);
        t1.create_column("bytes_col",     meta::sql_type_t::st_bytes, true, 16);
        t1.create_column("date_col",      meta::sql_type_t::st_date);
        t1.create_column("datetime_col",  meta::sql_type_t::st_datetime);
        t1.create_column("decimal_col",   meta::sql_type_t::st_decimal, true, 10, 2);
        t1.create_column("float_col",     meta::sql_type_t::st_float);
        t1.create_column("json_col",      meta::sql_type_t::st_json);
        t1.create_column("money_col",     meta::sql_type_t::st_money);
        t1.create_column("smallint_col",  meta::sql_type_t::st_smallint);
        t1.create_column("string_col",    meta::sql_type_t::st_string, true, 100);
        t1.create_column("string_nn_col", meta::sql_type_t::st_string, false, 100);
        t1.create_column("text_col",      meta::sql_type_t::st_text);
        t1.create_column("timestamp_col", meta::sql_type_t::st_timestamp);
        t1.create_column("wstring_col",   meta::sql_type_t::st_wstring, true, 50);
        t1.create_column("xml_col",       meta::sql_type_t::st_xml);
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
    [id] INTEGER NOT NULL,
    [bigint_col] BIGINT,
    [blob_col] VARBINARY(MAX),
    [bool_col] BIT,
    [bytes_col] VARBINARY(16),
    [date_col] DATE,
    [datetime_col] DATETIME,
    [decimal_col] DECIMAL(10, 2),
    [float_col] FLOAT,
    [json_col] NVARCHAR(MAX),
    [money_col] MONEY,
    [smallint_col] SMALLINT,
    [string_col] NVARCHAR(100),
    [string_nn_col] NVARCHAR(100) NOT NULL,
    [text_col] NVARCHAR(MAX),
    [timestamp_col] DATETIME2,
    [wstring_col] NVARCHAR(50),
    [xml_col] XML
))",
        m_table_name->schema_name(), m_table_name->object_name()
    );
    TestCreateTable(expected_sql);
}



}