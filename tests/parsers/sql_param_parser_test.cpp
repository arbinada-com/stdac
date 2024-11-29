/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#include <gtest/gtest.h>
#include "parsers/sql_param_parser.hpp"
#include <map>
#include <unordered_set>

using namespace std;

namespace stdac::test
{

class SQLParamParserTestFixture : public testing::Test
{
};

TEST_F(SQLParamParserTestFixture, Find)
{
    stdac::sql_param_parser pp;
    unordered_set<string> names;
    auto handler = [&](const std::string& param_name, std::string& value) -> bool {
        names.insert(param_name);
        value = "";
        return false;
    };
    string sql = "SELECT * FROM table WHERE col1 = @param1 AND col2 = '@param2' OR col3 = @param3";
    string sql_result = pp.run(sql, handler);
    EXPECT_EQ(sql, sql_result);
    EXPECT_EQ(names.size(), 2);
    EXPECT_TRUE(names.contains("param1"));
    EXPECT_TRUE(names.contains("param3"));
}

TEST_F(SQLParamParserTestFixture, FindCustomPrefix)
{
    stdac::sql_param_parser pp(':');
    unordered_set<string> names;
    auto handler = [&](const std::string& param_name, std::string& value) -> bool {
        names.insert(param_name);
        value = "";
        return false;
    };
    string sql = "SELECT * FROM table WHERE col1 = :param1 AND col2 = ':param2' OR col3 = :param3";
    string sql_result = pp.run(sql, handler);
    EXPECT_EQ(sql, sql_result);
    EXPECT_EQ(names.size(), 2);
    EXPECT_TRUE(names.contains("param1"));
    EXPECT_TRUE(names.contains("param3"));
}

TEST_F(SQLParamParserTestFixture, Subst)
{
    stdac::sql_param_parser pp;
    map<string, string> m_values = {
        {"param1", "value1"},
        {"param2", "value2"},
        {"param3", "value3"}
    };
    auto handler = [&](const std::string& param_name, std::string& value) -> bool {
        const auto it = m_values.find(param_name);
        if (it != m_values.cend())
        {
            value = it->second;
            return true;
        }
        return false;
    };
    EXPECT_EQ(pp.run("", handler), "");
    string sql = "SELECT * FROM table WHERE col1 = @param1 AND col2 = '@param2' OR col3 = @param3";
    EXPECT_EQ(pp.run(sql, handler), "SELECT * FROM table WHERE col1 = value1 AND col2 = '@param2' OR col3 = value3");
}

}