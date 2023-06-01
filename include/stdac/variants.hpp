/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once
#include <variant>
#include <string>
#include <cstdint>
#include <exception>
#include <typeinfo>
#include <fmt/format.h>

namespace stdac
{

class bad_dbvariant_access : public std::bad_variant_access
{
public:
    bad_dbvariant_access(const std::string& message);
    template<typename... Args>
    bad_dbvariant_access(const std::string& format, Args&& ... args)
        : bad_dbvariant_access(fmt::format(fmt::runtime(format), std::forward<Args>(args)...))
    {}
public:
    const std::string& message() const { return m_message; }
    const char* what() const noexcept override { return m_message.c_str(); }
protected:
    std::string m_message;
};

class bad_dbvariant_convertion : public bad_dbvariant_access
{
public:
    bad_dbvariant_convertion(const std::type_info& from_type, const std::type_info& to_type);
};


enum class dbvar_t
{
    vt_null = 0
    ,
    vt_bool
    ,
    vt_float
    ,
    vt_smallint,
    vt_int,
    vt_bigint
    ,
    vt_string
    ,
    vt_object
};

class dbvariant
{
    typedef std::variant<
        std::monostate,
        bool,
        double,
        int16_t, int32_t, int64_t,
        std::string
    > value_t;
public:
    dbvariant();
    dbvariant(const bool value);
    dbvariant(const double value);
    dbvariant(const int16_t value);
    dbvariant(const int value);
    dbvariant(const int64_t value);
    dbvariant(const std::string& value);
    dbvariant(const char value);
    dbvariant(const char* value);
    dbvariant(const dbvariant&) = default;
    dbvariant& operator =(const dbvariant&) = default;
    dbvariant(dbvariant&&) = default;
    dbvariant& operator =(dbvariant&&) = default;
public:
    void clear();
    static dbvariant null();
    bool is_null() const;
    dbvar_t type() const { return m_type; }
public:
    bool as_bool() const;
    int32_t as_smallint() const;
    int32_t as_int() const;
    int64_t as_bigint() const;
    double as_float() const;
    const std::string& as_string() const;
    bool is_int_number() const;
    bool is_string() const;
private:
    value_t m_value;
    dbvar_t m_type;
};

}
