/*
 ST DAC for C++
 (c) 2021 Serguei Tarassov (see license)
 */
#pragma once
#include <string>

namespace stdac
{

class utf8cvt
{
public:
    utf8cvt();
public:
    void to_utf16(const std::string& src, std::u16string& dest);
    std::u16string to_utf16(const std::string& src);
    void to_utf16w(const std::string& src, std::wstring& dest);
    std::wstring to_utf16w(const std::string& src);
};

class utf16cvt
{
public:
    explicit utf16cvt();
public:
    void to_utf8(const std::u16string& src, std::string& dest);
    std::string to_utf8(const std::u16string& src);
    void to_utf8(const std::wstring& src, std::string& dest);
    std::string to_utf8(const std::wstring& src);
};

}
