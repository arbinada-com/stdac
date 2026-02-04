/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#include <gtest/gtest.h>
#include "src/utils/config_utils.hpp"
#include <vector>
#include <cstdlib>
#include <iostream>
#include <fstream>
#include <filesystem>

using namespace std;
namespace fs = std::filesystem;

namespace stdac::test
{

class ConfigReaderTest : public testing::Test
{
protected:
    const std::vector<string> m_config_text1 = {
        "val1 = String value 1",
        "val2 = 12345",
        "val3 = 12345.6789",
        "val4 = true",
        "# comment",
        "[Section 1]",
        "; comment",
        "val1 = 45678",
        "val2 = false",
    };
};


TEST_F(ConfigReaderTest, ReadFromFile)
{
    fs::path file1 = "test_read_config.conf"; // fs::temp_directory_path() / "test_read_config.conf"
    ofstream fs(file1);
    for (const auto& s : m_config_text1)
    {
        fs << s << "\n";
    }
    fs.close();
    config_store cstore;
    config_reader reader(cstore);
    reader.read_file(file1);
    EXPECT_EQ(cstore.get_value("val1").as_string(), "String value 1");
    EXPECT_EQ(cstore.get_value("val2").as_int(), 12345);
    EXPECT_EQ(cstore.get_value("val3").as_float(), 12345.6789);
    EXPECT_TRUE(cstore.get_value("val4").as_bool());
    EXPECT_EQ(cstore.get_value("Section 1", "val1").as_int(), 45678);
    EXPECT_FALSE(cstore.get_value("Section 1", "val2").as_bool());
    fs::remove(file1);
}

}
