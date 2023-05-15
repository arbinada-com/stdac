/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once
#include <iostream>
#include <string>
#include <set>
#include <variant>

namespace stdac
{

class config_store
{
public:
    typedef std::variant<std::string, int, int64_t, double, bool> value_t;
public:
    void set_value(const std::string& name, const value_t& value);
    bool value_exists(const std::string& name);
};

class config_reader
{
public:
    config_reader(config_store& store);
public:
    void read_stream(std::istream& src);
    void read_file(const std::string& filename);
private:
    void clear();
private:
    config_store&  m_store;
    std::string    m_value_delimiter;
    std::set<char> m_line_comments;
};

}
