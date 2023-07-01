/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#include "stdac/metadata.hpp"

namespace stdac
{

qualified_name::qualified_name(const std::string& object_name)
    : qualified_name("", "", object_name)
{}

qualified_name::qualified_name(const std::string& schema_name, const std::string& object_name)
    : qualified_name("", schema_name, object_name)
{}

qualified_name::qualified_name(const std::string& database_name, const std::string& schema_name, const std::string& object_name)
    : m_database_name(database_name),
      m_schema_name(schema_name),
      m_object_name(object_name)
{}

std::string qualified_name::schema_name() const
{
    return m_schema_name;
}

std::string qualified_name::object_name() const
{
    return m_object_name;
}



}
