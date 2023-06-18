/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#include "dac_fixture.hpp"
#include <filesystem>
#include "parsers/provider_type_parser.hpp"

using namespace std;
namespace fs = std::filesystem;

namespace stdac::test
{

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

bool DacFixture::IsDBMSEnabled(const data_provider_t provider_type) const
{
    return m_conf.get_value_default(provider_type_parser().to_name(provider_type), "enabled", false).as_bool();
}

void DacFixture::CreateTestDatabase(data_provider_t provider_type)
{

}

void DacFixture::LoadConfig()
{
    const fs::path config_file_name = "stdac-test.conf";
    ASSERT_TRUE(fs::exists(config_file_name));
    m_conf.clear();
    config_reader reader(m_conf);
    reader.read_file(config_file_name);
}

}
