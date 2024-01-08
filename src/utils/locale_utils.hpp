/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once
#include <string>

namespace stdac
{

class locale_guard
{
public:
    locale_guard(int category, const char* new_locale_name);
    ~locale_guard();
private:
    int m_category;
    std::string m_old_locale_name;
};

class utf8cvt
{
public:
    utf8cvt();
public:
    void to_utf16(const std::string& src, std::u16string& dest);
    std::u16string to_utf16(const std::string& src);
    void to_utf16w(const std::string& src, std::wstring& dest);
    std::wstring to_utf16w(const std::string& src);
public:
};

class utf16cvt
{
public:
    utf16cvt();
public:
    void to_utf8(const std::u16string& src, std::string& dest);
    std::string to_utf8(const std::u16string& src);
    void to_utf8(const std::wstring& src, std::string& dest);
    std::string to_utf8(const std::wstring& src);
public:
    std::wstring to_lower(const std::wstring& ws);
    void to_lower_inplace(std::wstring& ws);
    std::wstring to_upper(const std::wstring& ws);
    void to_upper_inplace(std::wstring& ws);
};

}
