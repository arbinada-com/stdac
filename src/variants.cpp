#include "stdac/variants.hpp"
#include "utils/string_utils.hpp"

namespace stdac
{

//template<class... Ts> struct overload : Ts... { using Ts::operator()...; };
//template<class... Ts> overload(Ts...) -> overload<Ts...>; // line not needed in C++20...

/*
 * bad_dbvariant_access
 */
bad_dbvariant_access::bad_dbvariant_access(const std::string& message)
    : bad_variant_access(),
      m_message(message)
{}

/*
 * bad_dbvariant_convertion
 */
bad_dbvariant_convertion::bad_dbvariant_convertion(const std::type_info& from_type, const std::type_info& to_type)
    : bad_dbvariant_access(strutils::format("Invalid convertion from type {} to {}", from_type.name(), to_type.name()))
{}

/*
 * dbvariant
 */
dbvariant::dbvariant()
    : m_value(std::monostate()), m_type(dbvar_t::vt_null)
{}

dbvariant::dbvariant(const bool value)
    : m_value(value), m_type(dbvar_t::vt_bool)
{}

dbvariant::dbvariant(const double value)
    : m_value(value), m_type(dbvar_t::vt_float)
{}

dbvariant::dbvariant(const int16_t value)
    : m_value(value), m_type(dbvar_t::vt_smallint)
{}

dbvariant::dbvariant(const int value)
    : m_value(value), m_type(dbvar_t::vt_int)
{}

dbvariant::dbvariant(const int64_t value)
    : m_value(value), m_type(dbvar_t::vt_bigint)
{}

dbvariant::dbvariant(const std::string& value)
    : m_value(value), m_type(dbvar_t::vt_string)
{}

dbvariant::dbvariant(const char value)
    : m_value(std::string(1, value)), m_type(dbvar_t::vt_string)
{}

dbvariant::dbvariant(const char* value)
    : m_value(std::string(value)), m_type(dbvar_t::vt_string)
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
    return (std::get_if<std::monostate>(&m_value) != nullptr);
}

bool dbvariant::as_bool() const
{
    struct as_bool_visitor
    {
        bool operator()(const bool v)    { return v; }
        bool operator()(const double v)  { throw bad_dbvariant_convertion(typeid(v), typeid(bool)); }
        bool operator()(const int16_t v) { return v != 0; }
        bool operator()(const int32_t v) { return v != 0; }
        bool operator()(const int64_t v) { return v != 0; }
        bool operator()(const std::string& v)
        {
            if (v.size() > 3 && v.size() < 6)
            {
                std::string vlc = strutils::to_lower(v);
                if (vlc == "true") return true;
                if (vlc == "false") return false;
            }
            throw bad_dbvariant_convertion(typeid(v), typeid(bool));
        }
        bool operator()(const std::monostate& v) { throw bad_dbvariant_convertion(typeid(v), typeid(bool)); }
    };
    return std::visit(as_bool_visitor(), m_value);
}

const std::string& dbvariant::as_string() const
{
    return std::get<std::string>(m_value);
}

int32_t dbvariant::as_smallint() const
{
    return std::get<int16_t>(m_value);
}

int32_t dbvariant::as_int() const
{
    return std::get<int32_t>(m_value);
}

int64_t dbvariant::as_bigint() const
{
    return std::get<int64_t>(m_value);
}

double dbvariant::as_float() const
{
    return std::get<double>(m_value);
}

bool dbvariant::is_int_number() const
{
    return m_type == dbvar_t::vt_smallint
            || m_type == dbvar_t::vt_int
            || m_type == dbvar_t::vt_bigint;
}

bool dbvariant::is_string() const
{
    return std::holds_alternative<std::string>(m_value);
}

//
// Operators
bool operator ==(const dbvariant& v1, const dbvariant& v2)
{
    return false;
}

}
