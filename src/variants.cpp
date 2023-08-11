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
 * bad_dbvariant_comparison
 */
bad_dbvariant_comparison::bad_dbvariant_comparison(const std::type_info& type1, const std::type_info& type2)
    : bad_dbvariant_access(strutils::format("Invalid comparison between values of type {} with {}", type1.name(), type2.name()))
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

int16_t dbvariant::as_smallint() const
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
    struct compare_eq_visitor
    {
        bool operator()(const std::monostate&, const std::monostate&) { return true; }
        bool operator()(const std::monostate&, const bool&)           { return false; }
        bool operator()(const std::monostate&, const double&)         { return false; }
        bool operator()(const std::monostate&, const int16_t&)        { return false; }
        bool operator()(const std::monostate&, const int32_t&)        { return false; }
        bool operator()(const std::monostate&, const int64_t&)        { return false; }
        bool operator()(const std::monostate&, const std::string&)    { return false; }
        bool operator()(const bool, const std::monostate&)            { return false; }
        bool operator()(const double, const std::monostate&)          { return false; }
        bool operator()(const int16_t, const std::monostate&)         { return false; }
        bool operator()(const int32_t, const std::monostate&)         { return false; }
        bool operator()(const int64_t, const std::monostate&)         { return false; }
        bool operator()(const std::string&, const std::monostate&)    { return false; }
        //
        bool operator()(const bool v1, const bool v2)         { return v1 == v2; }
        bool operator()(const bool, const double)             { throw bad_dbvariant_comparison(typeid(bool), typeid(double)); }
        bool operator()(const bool v1, const int16_t v2)      { return v1 == v2; }
        bool operator()(const bool v1, const int32_t v2)      { return v1 == v2; }
        bool operator()(const bool v1, const int64_t v2)      { return v1 == v2; }
        bool operator()(const bool, const std::string&)       { throw bad_dbvariant_comparison(typeid(bool), typeid(std::string)); }
        bool operator()(const double v1, const bool v2)       { return operator()(v2, v1); }
        bool operator()(const int16_t v1, const bool v2)      { return v1 == v2; }
        bool operator()(const int32_t v1, const bool v2)      { return v1 == v2; }
        bool operator()(const int64_t v1, const bool v2)      { return v1 == v2; }
        bool operator()(const std::string& v1, const bool v2) { return operator()(v2, v1); }
        //
        bool operator()(const double v1, const double v2)       { return v1 == v2; }
        bool operator()(const double v1, const int16_t v2)      { return v1 == v2; }
        bool operator()(const double v1, const int32_t v2)      { return v1 == v2; }
        bool operator()(const double v1, const int64_t v2)      { return v1 == v2; }
        bool operator()(const double, const std::string&)       { throw bad_dbvariant_comparison(typeid(double), typeid(std::string)); }
        bool operator()(const int16_t v1, const double v2)      { return v1 == v2; }
        bool operator()(const int32_t v1, const double v2)      { return v1 == v2; }
        bool operator()(const int64_t v1, const double v2)      { return v1 == v2; }
        bool operator()(const std::string& v1, const double v2) { return operator()(v2, v1); }
        //
        bool operator()(const int16_t v1, const int16_t v2)      { return v1 == v2; }
        bool operator()(const int16_t v1, const int32_t v2)      { return v1 == v2; }
        bool operator()(const int16_t v1, const int64_t v2)      { return v1 == v2; }
        bool operator()(const int16_t, const std::string&)       { throw bad_dbvariant_comparison(typeid(int16_t), typeid(std::string)); }
        bool operator()(const int32_t v1, const int16_t v2)      { return v1 == v2; }
        bool operator()(const int64_t v1, const int16_t v2)      { return v1 == v2; }
        bool operator()(const std::string& v1, const int16_t v2) { return operator()(v2, v1); }
        //
        bool operator()(const int32_t v1, const int32_t v2)      { return v1 == v2; }
        bool operator()(const int32_t v1, const int64_t v2)      { return v1 == v2; }
        bool operator()(const int32_t, const std::string&)       { throw bad_dbvariant_comparison(typeid(int32_t), typeid(std::string)); }
        bool operator()(const int64_t v1, const int32_t v2)      { return v1 == v2; }
        bool operator()(const std::string& v1, const int32_t v2) { return operator()(v2, v1); }
        //
        bool operator()(const int64_t v1, const int64_t v2)      { return v1 == v2; }
        bool operator()(const int64_t, const std::string&)       { throw bad_dbvariant_comparison(typeid(int64_t), typeid(std::string)); }
        bool operator()(const std::string& v1, const int64_t v2) { return operator()(v2, v1); }
        //
        bool operator()(const std::string& v1, const std::string& v2) { return v1 == v2; }
    };
    return std::visit(compare_eq_visitor(), v1.m_value, v2.m_value);
}

/*
 * Namespace functions
 */
dbvariant dbnull()
{
    return dbvariant::null();
}

}
