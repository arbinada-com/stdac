/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#include <gtest/gtest.h>
#include <limits>
#include <string>
#include <vector>
#include "stdac/dataset.hpp"
#include "stdac/string_utils.hpp"
#include "utils/test_utils.hpp"

namespace stdac::test
{

using namespace std;


class DataFieldTest : public testing::Test
{
protected:
    rnd_helper m_rnd;
};


class DataRowTest : public testing::Test
{
protected:
    vector<string> m_col_names = {"Col 1", "Col 2", "Col 3"};
    vector<dbvariant> m_values = {12345, "Str 1", 123.45};
protected:
    void check(datarow& row) {
        for (meta::columns::size_type i = 0; i < row.size(); i++)
        {
            EXPECT_EQ(row.columns(i).name(), m_col_names[i]) << strutl::format("Col: {}", i);
            EXPECT_EQ(row.fields(row.columns(i).name()).value(), m_values[i]) << strutl::format("Col: {}", i);
            EXPECT_EQ(row.fields(i).value(), m_values[i]) << strutl::format("Col: {}", i);
            EXPECT_EQ(row[i].value(), m_values[i]) << strutl::format("Col: {}", i);
        }
    };
};


class DatasetTest : public testing::Test
{
protected:
    vector<string> m_col_names = {"Col 1", "Col 2", "Col 3"};
    vector<values_t> m_values = {
        {12345, "Str 1", 123.45},
        {67890, "Str 2", 67.89}
    };
protected:
    void check(const dataset& ds)
    {
        ASSERT_EQ(ds.columns().size(), m_col_names.size());
        for (meta::columns::size_type i = 0; i < ds.columns().size(); i++)
        {
            EXPECT_EQ(ds.columns(i).name(), m_col_names[i]) << strutl::format("Col: {}", i);
        }
        ASSERT_EQ(ds.size(), m_values.size());
        size_t i = 0;
        for (auto it = ds.cbegin(); it != ds.cend(); ++it, ++i)
        {
            const auto& expected_row_values = m_values[i];
            const auto& row = *it;
            for (size_t j = 0; j < expected_row_values.size(); ++j)
            {
                EXPECT_EQ(expected_row_values[j], row[j].value()) << strutl::format("Row: {}, col: {}", i, j);
            }
        }
    }
};

/*
 * Data fields
 */
TEST_F(DataFieldTest, CreateThenSet)
{
    meta::column col(m_rnd.random_string(32, 32));
    field fld(col);
    EXPECT_EQ(fld.column().name(), col.name());
    EXPECT_TRUE(fld.value().is_null()) << fld.value().as_string();
}

TEST_F(DataFieldTest, CreateAndSet)
{
    meta::column col(m_rnd.random_string(32, 32));
    int value = 12345;
    field fld(col, value);
    EXPECT_EQ(fld.column().name(), col.name());
    EXPECT_EQ(fld.value().as_int(), value);
}

TEST_F(DataFieldTest, Copy)
{
    meta::column col(m_rnd.random_string(32, 32));
    int value = 12345;
    field fld(col, value);
    auto fld_copy = fld;
    EXPECT_EQ(fld_copy.column().name(), fld.column().name());
    EXPECT_EQ(fld_copy.value(), fld.value());
}

/*
 * Data rows
 */
TEST_F(DataRowTest, SetValues)
{
    auto cols = meta::columns::create_from_names(m_col_names);
    datarow row(cols);
    for (datarow::size_type i = 0; i < row.size(); i++)
    {
        row[i] = m_values[i];
    }
    check(row);
}

TEST_F(DataRowTest, AssignValues)
{
    auto cols = meta::columns::create_from_names(m_col_names);
    datarow row(cols);
    for (datarow::size_type i = 0; i < row.size(); i++)
    {
        row[i].value(m_values[i]);
    }
    check(row);
}

TEST_F(DataRowTest, AssignAllValuesCopy)
{
    auto cols = meta::columns::create_from_names(m_col_names);
    datarow row(cols, m_values);
    check(row);
}

TEST_F(DataRowTest, AssignAllValuesMove)
{
    auto cols = meta::columns::create_from_names(m_col_names);
    auto values_copy = m_values;
    datarow row(cols, std::move(values_copy));
    check(row);
}

/*
 * Dataset
 */
TEST_F(DatasetTest, InsertRows)
{
    dataset ds;
    ds.set_columns(meta::columns::create_from_names(m_col_names));
    for (const auto& row_values : m_values)
    {
        ds.push_back(row_values);
    }
    check(ds);
}

TEST_F(DatasetTest, InsertThenSetFields)
{
    dataset ds;
    ds.set_columns(meta::columns::create_from_names(m_col_names));
    for (size_t i = 0; i < m_values.size(); i++)
    {
        auto& row_values = m_values[i];
        auto& row = ds.push_back();
        for (size_t j = 0; j < row_values.size(); j++)
        {
            row[j] = row_values[j];
        }
    }
    check(ds);
}

}
