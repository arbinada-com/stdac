/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#include <gtest/gtest.h>
#include <limits>
#include "stdac/metadata.hpp"
#include "stdac/exceptions.hpp"
#include "stdac/string_utils.hpp"

namespace stdac::test
{

using namespace std;

class MetadataTest : public testing::Test
{

};

TEST_F(MetadataTest, Column)
{
    string name = "Column 1 name";
    meta::column col1(name);
    EXPECT_EQ(name, col1.name());
    auto col2 = col1;
    EXPECT_EQ(name, col2.name());
}

TEST_F(MetadataTest, Columns)
{
    meta::columns cols;
    vector<string> col_names = {
        "Col 1", "Col 2", "Col 3", "Col 4"
    };
    // Fill
    cols.push_back(meta::column(col_names[0]));
    meta::column col2(col_names[1]);
    cols.push_back(std::move(col2));
    EXPECT_THROW(cols.push_back(col_names[1]), meta::duplicate_column_exception);
    cols.push_back(col_names[2]);
    cols.push_back(std::make_unique<meta::column>(col_names[3]));
    EXPECT_EQ(cols.size(), 4);
    // Sequential access
    for (size_t i = 0; const meta::column_ptr_t& col : cols)
    {
        EXPECT_EQ(col->name(), col_names[i]);
        i++;
    }
    // Random access by index
    for (meta::columns::size_type i = 0; i < cols.size(); ++i)
    {
        EXPECT_EQ(cols[i].name(), col_names[i]);
    }
    // Random access by name
    for (size_t i = 0; i < col_names.size(); i++)
    {
        const string col_name = col_names[i];
        const auto it = cols.find(col_name);
        ASSERT_FALSE(it == cols.cend());
        EXPECT_EQ((*it)->name(), col_name);
        EXPECT_FALSE(cols.find(strutl::to_lower(col_name)) == cols.cend());
        EXPECT_FALSE(cols.find(strutl::to_upper(col_name)) == cols.cend());
        const meta::column col = cols.get_by_name(col_name);
        EXPECT_EQ(col.name(), col_name);
        //
        meta::columns::size_type index = cols.index_of(col_name);
        EXPECT_EQ(index, i);
    }
    // Random access errors
    EXPECT_THROW(cols[-1], stdac::out_of_range_exception);
    EXPECT_THROW(cols[5], stdac::out_of_range_exception);
    EXPECT_THROW(cols["Col 234"], meta::column_not_found_exception);
    EXPECT_THROW(cols.get_by_name("Col 234"), meta::column_not_found_exception);
}

}
