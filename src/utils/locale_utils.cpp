/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#define _SILENCE_CXX17_CODECVT_HEADER_DEPRECATION_WARNING
#include "stdac/platforms.h"
#include "locale_utils.hpp"
#include <locale>
#include <codecvt>
#include <algorithm>
#include <functional>
#include <cwctype>

namespace stdac
{

/*
 * locale_guard class
 */
locale_guard::locale_guard(int category, const char* new_locale_name)
    : m_category(category)
{
    m_old_locale_name = std::setlocale(m_category, nullptr);
    std::setlocale(m_category, new_locale_name);
}

locale_guard::~locale_guard()
{
    std::setlocale(m_category, m_old_locale_name.c_str());
}

/*
 * utf8cvt
 */
utf8cvt::utf8cvt()
{}

void utf8cvt::to_utf16(const std::string& src, std::u16string& dest)
{
    dest = std::wstring_convert<std::codecvt_utf8_utf16<char16_t>, char16_t>{}.from_bytes(src);
}

std::u16string utf8cvt::to_utf16(const std::string& src)
{
    std::u16string dest;
    to_utf16(src, dest);
    return dest;
}

void utf8cvt::to_utf16w(const std::string& src, std::wstring& dest)
{
    dest = std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>, wchar_t>{}.from_bytes(src);
}

std::wstring utf8cvt::to_utf16w(const std::string& src)
{
    std::wstring dest;
    to_utf16w(src, dest);
    return dest;
}

/*
 * utf16cvt
 */
utf16cvt::utf16cvt()
{}

void utf16cvt::to_utf8(const std::u16string& src, std::string& dest)
{
    dest = std::wstring_convert<std::codecvt_utf8_utf16<char16_t>, char16_t>{}.to_bytes(src);
}

void utf16cvt::to_utf8(const std::wstring& src, std::string& dest)
{
    dest = std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>, wchar_t>{}.to_bytes(src);
}

std::string utf16cvt::to_utf8(const std::wstring& src)
{
    std::string dest;
    to_utf8(src, dest);
    return dest;
}

std::wstring utf16cvt::to_lower(const std::wstring& ws)
{
    std::wstring ws2(ws);
    to_lower_inplace(ws2);
    return ws2;
}

void utf16cvt::to_lower_inplace(std::wstring& ws)
{
    locale_guard lg(LC_ALL, "");
    std::transform(ws.begin(), ws.end(), ws.begin(), std::towlower);
}

std::wstring utf16cvt::to_upper(const std::wstring& ws)
{
    std::wstring ws2(ws);
    to_upper_inplace(ws2);
    return ws2;
}

void utf16cvt::to_upper_inplace(std::wstring& ws)
{
    locale_guard lg(LC_ALL, "");
    std::transform(ws.begin(), ws.end(), ws.begin(), std::towupper);
}

std::string utf16cvt::to_utf8(const std::u16string& src)
{
    std::string dest;
    to_utf8(src, dest);
    return dest;
}

}
