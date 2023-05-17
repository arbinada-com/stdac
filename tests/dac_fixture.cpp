/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#include "dac_fixture.hpp"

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

}

void DacFixture::CreateTestDatabase(data_provider_t provider_type)
{

}

void DacFixture::LoadConfig()
{

}

}
