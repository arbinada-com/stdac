/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once
#include <iostream>
#include <string>
#include <set>
#include <map>
#include "stdac/exceptions.hpp"
#include "stdac/variants.hpp"

namespace stdac
{

class config_item_name
{
public:
    explicit config_item_name(const std::string& value_name);
    config_item_name(const std::string& section_name, const std::string& value_name);
    config_item_name(const config_item_name&) = default;
    config_item_name& operator =(const config_item_name&) = default;
    config_item_name(config_item_name&&) = default;
    config_item_name& operator =(config_item_name&&) = default;
public:
    std::string full_name() const;
    const std::string& section_name() const { return m_section_name; }
    const std::string& value_name() const { return m_value_name; }
private:
    std::string m_section_name;
    std::string m_value_name;
};

class config_store
{
    typedef std::map<std::string, dbvariant> section_data_t;
    typedef std::map<std::string, section_data_t> data_t;
public:
    config_store() = default;
    config_store(const config_store&) = default;
    config_store& operator =(const config_store&) = default;
    config_store(config_store&&) = default;
    config_store& operator =(config_store&&) = default;
public:
    void clear();
    dbvariant get_value(const config_item_name& name) const;
    dbvariant get_value_default(const config_item_name& name, const dbvariant& default_value) const;
    dbvariant get_value(const std::string& value_name) const;
    dbvariant get_value_default(const std::string& value_name, const dbvariant& default_value) const;
    dbvariant get_value(const std::string& section_name, const std::string& value_name) const;
    dbvariant get_value_default(const std::string& section_name, const std::string& value_name, const dbvariant& default_value) const;
    void set_value(const config_item_name& name, const dbvariant& value);
    bool value_exists(const config_item_name& name);
private:
    dbvariant internal_get_value(const config_item_name& name, const dbvariant& default_value, const bool throw_exception) const;
private:
    static std::string to_key(const std::string& name);
private:
    data_t m_data;
};

class config_store_exception : public stdac::exception
{
public:
    config_store_exception(const std::string& msg_fmt, const config_item_name& name);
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
