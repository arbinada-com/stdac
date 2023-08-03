/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#include <gtest/gtest.h>
#include <limits>
#include "stdac/dataset.hpp"

namespace stdac::test
{

using namespace std;

class DatasetTest : public testing::Test
{

};


TEST_F(DatasetTest, Columns)
{
    string name = "Column 1 name";
    auto col = dbcolumn(name);
    EXPECT_EQ(name, col.name());
}

TEST_F(DatasetTest, Fields)
{
    auto col1 = std::make_shared<dbcolumn>("Col 1");
    auto col2 = std::make_shared<dbcolumn>("Col 2");
    auto field1 = dbfield(col1);
    EXPECT_EQ(field1.column().name(), col1->name());
    EXPECT_TRUE(field1.value().is_null()) << field1.value().as_string();
}

}
