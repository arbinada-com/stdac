/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once

#include <string>

namespace stdac
{

class qualified_name
{
public:
    qualified_name() = delete;
    explicit qualified_name(const std::string& object_name);
    qualified_name(const std::string& schema_name, const std::string& object_name);
    qualified_name(const std::string& database_name, const std::string& schema_name, const std::string& object_name);
    qualified_name(const qualified_name&) = default;
    qualified_name& operator =(const qualified_name&) = default;
    qualified_name(qualified_name&&) = default;
    qualified_name& operator =(qualified_name&&) = default;
public:
    std::string schema_name() const;
    std::string object_name() const;
protected:
    std::string m_database_name;
    std::string m_schema_name;
    std::string m_object_name;
};

}
