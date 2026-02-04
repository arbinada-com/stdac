/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#include <gtest/gtest.h>
#include <vector>
#include <string>
#include <memory>
#include "stdac/containers.hpp"
#include "stdac/variants.hpp"
#include "stdac/string_utils.hpp"

namespace stdac::test
{

using namespace std;

/*
 * Named collection
 */

using vars_t = named_collection<dbvariant>;

class NamedCollectionTest : public testing::Test
{
protected:
    vector<string> m_names { "Var 1", "Var 2", "Var 3" };
    vector<dbvariant> m_values = { 12345, "Value 2", 456.78 };
protected:
    vars_t create_collection(bool ignore_case)
    {
        vars_t vars(ignore_case);
        for (size_t i = 0; i < m_names.size(); ++i)
        {
            vars[m_names[i]] = m_values[i];
        }
        return vars;
    }
    string mix_case(string name)
    {
        string result;
        for (size_t i = 0; i < name.size(); ++i)
        {
            result = i % 2 == 0 ? strutl::to_lower(name[i]) : strutl::to_upper(name[i]);
        }
        return result;
    }
};

TEST_F(NamedCollectionTest, Read)
{
    vars_t vars = create_collection(true);
    for (size_t i = 0; i < m_names.size(); ++i)
    {
        string& name = m_names[i];
        dbvariant& value = m_values[i];
        EXPECT_EQ(vars[name], value) << "Name: " << name;
        EXPECT_NE(vars.find(name), vars.cend());
        name = strutl::to_upper(name);
        EXPECT_EQ(vars[name], value) << "Name: " << name;
        vars_t::const_iterator it21 = vars.find(name);
        EXPECT_NE(it21, vars.cend());
        vars_t::iterator it22 = vars.find(name);
        EXPECT_NE(it22, vars.end());
    }
}

TEST_F(NamedCollectionTest, ReadCaseSensitive)
{
    vars_t vars = create_collection(false);
    for (size_t i = 0; i < m_names.size(); ++i)
    {
        string& name = m_names[i];
        dbvariant& value = m_values[i];
        EXPECT_EQ(vars[name], value) << "Name: " << name;
        EXPECT_NE(vars.find(name), vars.cend());
        name = strutl::to_upper(name);
        EXPECT_EQ(vars.find(name), vars.cend());
    }
}

TEST_F(NamedCollectionTest, Update)
{
    vars_t vars = create_collection(true);
    for (size_t i = 0; i < m_names.size(); ++i)
    {
        vars[m_names[i]] = m_values[m_names.size() - i - 1];
    }
    for (size_t i = 0; i < m_names.size(); ++i)
    {
        string& name = m_names[i];
        dbvariant& value = m_values[m_names.size() - i - 1];
        EXPECT_EQ(vars[name], value) << "Name: " << name;
    }
}

TEST_F(NamedCollectionTest, Delete)
{
    vars_t vars = create_collection(true);
    size_t expected = m_values.size();
    EXPECT_EQ(vars.size(), expected);
    auto it = vars.erase(m_names[0]);
    EXPECT_EQ(it->second, m_values[1]);
    expected--;
    EXPECT_EQ(vars.size(), expected);
}

TEST_F(NamedCollectionTest, Errors)
{
    vars_t vars = create_collection(true);
    EXPECT_THROW(vars.at("12345").as_int(), value_not_found_exception);
}

/*
 * unique_indexed_list
 */
class DTO
{
public:
    DTO() {}
    DTO(const int int_value, const string& str_value)
        : m_int_value(int_value), m_str_value(str_value)
    {}
    DTO(const DTO&) = default;
    DTO& operator = (const DTO&) = default;
    DTO(DTO&&) = default;
    DTO& operator = (DTO&&) = default;
    virtual ~DTO() {}
public:
    bool operator == (const DTO& rhs) const
    {
        return m_int_value == rhs.m_int_value && m_str_value == rhs.m_str_value;
    }
public:
    virtual std::string get_type_name() const { return "DTO"; }
public:
    std::string str_value() const { return m_str_value; }
    int int_value() const { return m_int_value; }
private:
    int    m_int_value = 0;
    string m_str_value;
};

class DTOExt :  public DTO
{
public:
    DTOExt(const int int_value, const std::string& str_value)
        : DTO(int_value, str_value)
    {}
public:
    std::string get_type_name() const override { return "DTOExt"; }
};


using DTOUniqueIndexedList = stdac::unique_indexed_list<DTO, &DTO::str_value>;

class UniqueIndexedListTest : public testing::Test
{
protected:
    void FillData(DTOUniqueIndexedList& v)
    {
        v.clear();
        // Inplace insert
        v.push_back<DTO>(1, "Val 1");
        v.push_back<DTOExt>(2, "Val 2");
        // Move insert
        v.push_back(make_unique<DTO>(3, "Val 3"));
    }
};


TEST_F(UniqueIndexedListTest, InsertEraseClear)
{
    DTOUniqueIndexedList lst;
    EXPECT_TRUE(lst.ignore_case());
    FillData(lst);
    ASSERT_EQ(3u, lst.size()) << "init";
    int i = 1;
    for (DTOUniqueIndexedList::iterator it = lst.begin(); it != lst.end(); it++)
    {
        ASSERT_EQ(i, it->int_value()) << "for iterator 1";
        ASSERT_EQ("Val " + std::to_string(i), it->str_value()) << "for iterator 2";
        i++;
    }
    i = 1;
    for (const DTO& data : lst)
    {
        ASSERT_EQ(i, data.int_value()) << "foreach 1";
        ASSERT_EQ("Val " + std::to_string(i), data.str_value()) << "foreach 2";
        i++;
    }
    DTOUniqueIndexedList::iterator it = lst.find("Val 1");
    EXPECT_EQ(it->get_type_name(), "DTO");
    it = lst.find("Val 2");
    EXPECT_EQ(it->get_type_name(), "DTOExt");
    //
    it = lst.begin();
    EXPECT_EQ(1, it->int_value()) << "begin";
    auto& obj1 = lst.back();
    auto& obj2 = lst.back();
    EXPECT_EQ(obj1.int_value(), obj2.int_value());
    EXPECT_EQ(&obj1, &obj2);
    EXPECT_TRUE(lst.contains("val 1"));
    it = lst.find("VAL 1");
    EXPECT_TRUE(it != lst.end());
    EXPECT_EQ(it->int_value(), it->int_value());
    it = lst.erase(lst.begin());
    ASSERT_TRUE(it != lst.end());
    EXPECT_EQ(2u, lst.size()) << "erase 1.1";
    EXPECT_EQ(2, it->int_value()) << "erase 1.2";
    it++;
    EXPECT_EQ(3, it->int_value()) << "it++";
    it = lst.erase("VAL 2");
    ASSERT_TRUE(it != lst.end());
    EXPECT_EQ(1u, lst.size()) << "erase 2.1";
    EXPECT_EQ(3, it->int_value()) << "erase 2.2";
    lst.clear();
    EXPECT_EQ(0u, lst.size()) << "clear";
}

}
