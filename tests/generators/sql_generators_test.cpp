/*
 ST DAC for C++
 (c) 2023-2026 Serguei Tarassov <serge@arbinada.com>
 */
#include "dac_fixture.hpp"
#include "stdac/metadata.hpp"
#include "src/generators/sql_generators.hpp"

namespace stdac::test
{

using namespace std;

class SQLGeneratorTest : public DacFixtureBase
{
protected:
    void TestCreateTable()
    {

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

TEST_F(SQLServerSQLGeneratorTest, CreateTable) { TestCreateTable(); }



}