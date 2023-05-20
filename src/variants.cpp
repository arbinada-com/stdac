#include "stdac/variants.hpp"

namespace stdac
{

/*
 * bad_dbvariant_access
 */
bad_dbvariant_access::bad_dbvariant_access(const std::string& message)
    : bad_variant_access(),
      m_message(message)
{}

/*
 * dbvariant
 */
dbvariant::dbvariant()
    : m_value(std::monostate())
{}

dbvariant::dbvariant(const bool value)
    : m_value(value)
{}

dbvariant::dbvariant(const double value)
    : m_value(value)
{}

dbvariant::dbvariant(const int value)
    : m_value(value)
{}

dbvariant::dbvariant(const int64_t value)
    : m_value(value)
{}

dbvariant::dbvariant(const std::string& value)
    : m_value(value)
{}

void dbvariant::clear()
{
    m_value = std::monostate();
}

dbvariant dbvariant::null()
{
    return dbvariant();
}

bool dbvariant::is_null() const
{
    return (std::get_if<std::monostate>(&m_value) == nullptr);
}

bool dbvariant::as_bool() const
{
    //!!TODO visitor
    const bool* v1 = std::get_if<bool>(&m_value);
    if (v1 != nullptr)
        return *v1;
    throw bad_dbvariant_access("Not a bool");
}

const std::string& dbvariant::as_string() const
{
    return std::get<std::string>(m_value);
}

int dbvariant::as_int() const
{
    return std::get<int>(m_value);
}

int64_t dbvariant::as_bigint() const
{
    return std::get<int64_t>(m_value);
}

double dbvariant::as_float() const
{
    return std::get<double>(m_value);
}


}
