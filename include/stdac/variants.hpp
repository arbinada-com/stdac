/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once
#include <variant>
#include <string>
#include <cstdint>
#include <exception>

namespace stdac
{

class bad_dbvariant_access : public std::bad_variant_access
{
public:
    bad_dbvariant_access(const std::string& message);
public:
    const std::string& message() const { return m_message; }
    const char* what() const noexcept override { return m_message.c_str(); }
private:
    std::string m_message;
};

class dbvariant
{
    typedef std::variant<std::monostate, std::string, int, int64_t, double, bool> value_t;
public:
    dbvariant();
    dbvariant(const bool value);
    dbvariant(const double value);
    dbvariant(const int value);
    dbvariant(const int64_t value);
    dbvariant(const std::string& value);
    dbvariant(const dbvariant&) = default;
    dbvariant& operator =(const dbvariant&) = default;
    dbvariant(dbvariant&&) = default;
    dbvariant& operator =(dbvariant&&) = default;
public:
    void clear();
    static dbvariant null();
    bool is_null() const;
public:
    bool as_bool() const;
    int as_int() const;
    int64_t as_bigint() const;
    double as_float() const;
    const std::string& as_string() const;
private:
    value_t m_value = std::monostate();
};

}
