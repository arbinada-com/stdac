/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once
#include <variant>
#include <string>
#include <vector>
#include <cstdint>
#include <exception>
#include <typeinfo>

namespace stdac
{

class bad_dbvariant_access : public std::bad_variant_access
{
public:
    explicit bad_dbvariant_access(const std::string& message);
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

class bad_dbvariant_comparison : public bad_dbvariant_access
{
public:
    bad_dbvariant_comparison(const std::type_info& type1, const std::type_info& type2);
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
    dbvariant(const dbvariant&) = default;
    dbvariant& operator =(const dbvariant&) = default;
    dbvariant(dbvariant&&) = default;
    dbvariant& operator =(dbvariant&&) = default;
    //
    dbvariant(const bool value);
    dbvariant(const double value);
    dbvariant(const int16_t value);
    dbvariant(const int value);
    dbvariant(const int64_t value);
    dbvariant(const std::string& value);
    dbvariant(const char value);
    dbvariant(const char* value);
public:
    // cast operators
    operator bool() const { return as_bool(); }
    operator double() const { return as_float(); }
    operator int() const { return as_int(); }
    operator int64_t() const { return as_bigint(); }
    operator std::string() const { return as_string(); }
public:
    // Operations
    // variant
    friend bool operator ==(const dbvariant& v1, const dbvariant& v2);
public:
    void clear();
    static dbvariant null();
    bool is_null() const;
    dbvar_t type() const { return m_type; }
public:
    bool as_bool() const;
    int16_t as_smallint() const;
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


dbvariant dbnull();

using values_t = std::vector<dbvariant>;

}
