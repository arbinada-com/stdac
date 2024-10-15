/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#include "string_utils.hpp"
#include <algorithm>
#include <locale>
#include <codecvt>

namespace stdac
{

/*
 * strutils
 */
bool strutils::equal_ci(const std::string& s1, const std::string& s2)
{
    if (s1.size() != s2.size())
        return false;
    for (size_t i = 0; i != s1.size(); ++i)
        if (std::tolower(s1[i]) != std::tolower(s2[i]))
            return false;
    return true;
}

std::string strutils::ltrim(std::string s)
{
    ltrim_inplace(s);
    return s;
}

void strutils::ltrim_inplace(std::string& s)
{
    s.erase(
        s.begin(),
        std::find_if(s.begin(), s.end(), [](unsigned char ch) { return !std::isspace(ch); })
    );
}


std::string strutils::rtrim(std::string s)
{
    rtrim_inplace(s);
    return s;
}

void strutils::rtrim_inplace(std::string& s)
{
    s.erase(
        std::find_if(s.rbegin(), s.rend(), [](unsigned char ch) { return !std::isspace(ch); }).base(),
        s.end()
    );
}


std::string strutils::trim(std::string s)
{
    trim_inplace(s);
    return s;
}

void strutils::trim_inplace(std::string& s)
{
    ltrim_inplace(s);
    rtrim_inplace(s);
}

std::string strutils::to_lower(std::string s)
{
    to_lower_inplace(s);
    return s;
}

char strutils::to_lower(char c)
{
    std::string s(1, c);
    to_lower_inplace(s);
    return s.front();
}

void strutils::to_lower_inplace(std::string& s)
{
    std::for_each(s.begin(), s.end(), [&](char& ch) { ch = std::tolower(ch); });
}

std::string strutils::to_upper(std::string s)
{
    to_upper_inplace(s);
    return s;
}

char strutils::to_upper(char c)
{
    std::string s(1, c);
    to_upper_inplace(s);
    return s.front();
}

void strutils::to_upper_inplace(std::string& s)
{
    std::for_each(s.begin(), s.end(), [&](char& ch) { ch = std::toupper(ch); });
}

/*
 * strcvt
 */
std::string strcvt::wstring_to_utf8(const std::wstring& s)
{
    std::wstring_convert<std::codecvt_utf8<wchar_t>> cvt;
    return cvt.to_bytes(s);
}

std::wstring strcvt::utf8_to_wstring(const std::string& s)
{
    std::wstring_convert<std::codecvt_utf8<wchar_t>> cvt;
    return cvt.from_bytes(s);
}

}
