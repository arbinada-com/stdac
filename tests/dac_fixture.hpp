/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once
#include <gtest/gtest.h>
#include "stdac/data_providers.hpp"
#include "utils/config_utils.hpp"

namespace stdac::test
{

class NameGenerator
{
public:
    std::string GetUniqueName(const std::string& format) const;
    std::string GetUniqueTableName() const;
private:
    static std::atomic<int> m_counter;
};


class DacFixtureBase : public testing::Test
{
protected:
    data_provider_t m_data_provider_type = data_provider_t::unknown;
};


class DacFixture : public DacFixtureBase
{
public:
    static std::string GetConnStrAdmin(const config_store& conf, data_provider_t provider_type);
    std::string GetConnStrAdmin();
    static std::string GetConnStrUser(const config_store& conf, data_provider_t provider_type);
    std::string GetConnStrUser();
protected:
    void SetUp() override;
    void TearDown() override;
protected:
    void DataWillBeChanged();
    bool IsDBMSEnabled(const data_provider_t provider_type) const;
private:
    void CreateTestDatabase(data_provider_t provider_type);
    void LoadConfig();
protected:
    bool          m_rebuild_database_required = true;
    config_store  m_conf;
    NameGenerator m_name_gen;
};


class TestDatabaseBuilder
{
public:
    TestDatabaseBuilder(const config_store& conf, data_provider_t provider_type);
public:
    virtual void build() = 0;
protected:
    const config_store& m_conf;
    data_provider_t     m_provider_type = data_provider_t::unknown;
};

class TestDatabaseBuilderMySQL : public TestDatabaseBuilder
{
public:
    TestDatabaseBuilderMySQL(const config_store& conf, data_provider_t provider_type)
        : TestDatabaseBuilder(conf, provider_type)
    {}
public:
    void build() override;
};

class TestDatabaseBuilderPostgres : public TestDatabaseBuilder
{
public:
    TestDatabaseBuilderPostgres(const config_store& conf, data_provider_t provider_type)
        : TestDatabaseBuilder(conf, provider_type)
    {}
public:
    void build() override;
};

class TestDatabaseBuilderSQLServer : public TestDatabaseBuilder
{
public:
    TestDatabaseBuilderSQLServer (const config_store& conf, data_provider_t provider_type)
        : TestDatabaseBuilder(conf, provider_type)
    {}
public:
    void build() override;
};

}

