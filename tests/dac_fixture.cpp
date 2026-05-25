/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#include "dac_fixture.hpp"
#include <filesystem>
#include "parsers/provider_type_parser.hpp"
#include "stdac/connection.hpp"
#include "common/connection_strings.hpp"
#include "parsers/connection_string_parser.hpp"
#include "stdac/string_utils.hpp"

using namespace std;
namespace fs = std::filesystem;

namespace stdac::test
{

/*
 * NameGenerator
 */
std::atomic<int> NameGenerator::m_counter = 1;

std::string NameGenerator::GetUniqueName(const std::string& format) const
{
    return strutl::format(format, m_counter++);
}

std::string NameGenerator::GetUniqueTableName() const
{
    return GetUniqueName("tbl_{}");
}


/*
 * DacFixture
 */
string DacFixture::GetConnStrAdmin(const config_store& conf, data_provider_t provider_type)
{
    return conf.get_value(provider_type_parser::to_name(provider_type), "conn_str_admin").as_string();
}

string DacFixture::GetConnStrAdmin()
{
    return GetConnStrAdmin(m_conf, m_data_provider_type);
}

string DacFixture::GetConnStrUser(const config_store& conf, data_provider_t provider_type)
{
    return conf.get_value(provider_type_parser::to_name(provider_type), "conn_str_user").as_string();
}

string DacFixture::GetConnStrUser()
{
    return GetConnStrUser(m_conf, m_data_provider_type);
}

void DacFixture::SetUp()
{
    if (m_data_provider_type != data_provider_t::unknown)
    {
        LoadConfig();
        if (!IsDBMSEnabled(m_data_provider_type))
        {
            GTEST_SKIP();
        }
        else
        {
            if (m_rebuild_database_required)
            {
                CreateTestDatabase(m_data_provider_type);
                m_rebuild_database_required = false;
            }
        }
    }
}

void DacFixture::TearDown()
{

}

void DacFixture::DataWillBeChanged()
{
    m_rebuild_database_required = true;
}

bool DacFixture::IsDBMSEnabled(const data_provider_t provider_type) const
{
    return m_conf.get_value_default(provider_type_parser::to_name(provider_type), "enabled", false).as_bool();
}

void DacFixture::CreateTestDatabase(data_provider_t provider_type)
{
    std::unique_ptr<TestDatabaseBuilder> builder;
    switch (provider_type)
    {
    case data_provider_t::mysql:
        builder = std::make_unique<TestDatabaseBuilderMySQL>(m_conf, provider_type);
        break;
    case data_provider_t::postgresql:
        builder = std::make_unique<TestDatabaseBuilderPostgres>(m_conf, provider_type);
        break;
    case data_provider_t::sqlserver:
        builder = std::make_unique<TestDatabaseBuilderSQLServer>(m_conf, provider_type);
        break;
    default:
        FAIL() << "TestDatabaseBuilder: unsupported provider type: "
               << provider_type_parser::to_name(provider_type)
               << "(" << int(provider_type) << ")";
    }
    builder->build();
}

void DacFixture::LoadConfig()
{
    std::error_code ec;
    const fs::path config_file_name = fs::absolute("stdac-test.conf", ec);
    ASSERT_TRUE(fs::exists(config_file_name)) << "Configuration file not found: " << config_file_name;
    m_conf.clear();
    config_reader reader(m_conf);
    reader.read_file(config_file_name);
}

/*
 * Test database builders
 */

TestDatabaseBuilder::TestDatabaseBuilder(const config_store& conf, data_provider_t provider_type)
    : m_conf(conf),
      m_provider_type(provider_type)
{}

/*
 * PostgreSQL
 */
void TestDatabaseBuilderPostgres::build()
{
    connection cn(DacFixture::GetConnStrAdmin(m_conf, m_provider_type));
    connection_string_data cs_user = connection_string_parser().parse(DacFixture::GetConnStrUser(m_conf, m_provider_type));
    ASSERT_FALSE(cs_user.database().empty()) << "Test database not specified";
    cn.open();
    cn.execute(strutl::format("SELECT pg_terminate_backend(pid) FROM pg_stat_activity WHERE datname = '{}'", cs_user.database()));
    cn.execute(strutl::format("DROP DATABASE IF EXISTS {}", cs_user.database()));
    cn.execute(strutl::format("DROP ROLE IF EXISTS {}", cs_user.user_name()));
    cn.execute(strutl::format("CREATE ROLE {} LOGIN PASSWORD '{}'", cs_user.user_name(), cs_user.password()));
    cn.execute(strutl::format("CREATE DATABASE {} WITH OWNER = {}", cs_user.database(), cs_user.user_name()));
}

/*
 * SQL Server
 */
void TestDatabaseBuilderSQLServer::build()
{
    connection cn(DacFixture::GetConnStrAdmin(m_conf, m_provider_type));
    connection_string_data cs_user = connection_string_parser().parse(DacFixture::GetConnStrUser(m_conf, m_provider_type));
    ASSERT_FALSE(cs_user.database().empty()) << "Test database not specified";
    cn.open();
    cn.execute(strutl::format("DROP DATABASE IF EXISTS {}", cs_user.database()));
    cn.execute(strutl::format("CREATE DATABASE {}", cs_user.database()));
    cn.execute(strutl::format("DROP USER IF EXISTS {}", cs_user.user_name()));
    cn.execute(strutl::format(
        "IF NOT EXISTS(SELECT 1 FROM syslogins WHERE name = '{0}') CREATE LOGIN {0} WITH PASSWORD='{1}'",
        cs_user.user_name(), cs_user.password()));
    cn.execute(strutl::format("CREATE USER {0} FOR LOGIN {0}", cs_user.user_name()));
    cn.execute(strutl::format("CREATE USER {0} FOR LOGIN {0}", cs_user.user_name()));
}

/*
 * MySQL
 */
void TestDatabaseBuilderMySQL::build()
{
    connection cn(DacFixture::GetConnStrAdmin(m_conf, m_provider_type));
    connection_string_data cs_user = connection_string_parser().parse(DacFixture::GetConnStrUser(m_conf, m_provider_type));
    ASSERT_FALSE(cs_user.database().empty()) << "Test database not specified";
    cn.open();
    cn.execute(strutl::format("DROP DATABASE IF EXISTS {}", cs_user.database()));
    cn.execute(strutl::format("CREATE DATABASE {}", cs_user.database()));
    // Recreate test user
    cn.execute(strutl::format("DROP USER IF EXISTS '{0}'@'%'", cs_user.user_name()));
    cn.execute(strutl::format("CREATE USER '{0}'@'%' IDENTIFIED BY '{1}'", cs_user.user_name(), cs_user.password()));
    // Give the test user full access to the test DB
    cn.execute(strutl::format("GRANT ALL PRIVILEGES ON {0}.* TO '{1}'@'%'", cs_user.database(), cs_user.user_name()));
    cn.execute("FLUSH PRIVILEGES");
}

}
