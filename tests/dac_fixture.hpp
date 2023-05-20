/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once
#include <gtest/gtest.h>
#include "data_providers.hpp"
#include "utils/config_utils.hpp"

namespace stdac::test
{

class DacFixture : public testing::Test
{
protected:
    void SetUp() override;
    void TearDown() override;
protected:
    bool IsDBMSEnabled(const data_provider_t provider_type) const;
private:
    void CreateTestDatabase(data_provider_t provider_type);
    void LoadConfig();
protected:
    data_provider_t m_data_provider_type        = data_provider_t::unknown;
    bool            m_rebuild_database_required = true;
    config_store    m_conf;
};

}

