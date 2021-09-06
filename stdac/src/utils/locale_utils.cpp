/*
 ST DAC for C++
 (c) 2021 Serguei Tarassov (see license)
 */
#define _SILENCE_CXX17_CODECVT_HEADER_DEPRECATION_WARNING
#include "locale_utils.h"
#include <codecvt>
#include "platforms.h"

namespace stdac
{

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

std::string utf16cvt::to_utf8(const std::u16string& src)
{
    std::string dest;
    to_utf8(src, dest);
    return dest;
}

}
