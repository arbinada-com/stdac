/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#include <gtest/gtest.h>
#include <string>
#include <memory>
#include "stdac/containers.hpp"

namespace stdac::test
{

using namespace std;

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
