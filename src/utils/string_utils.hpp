/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once
#include <string>
#include <vector>
#include <fmt/format.h>

namespace stdac
{

using strings_t = std::vector<std::string>;

class strutl
{
public:
    //
    static bool equal_ci(const std::string& s1, const std::string& s2);
    // GCC C++20 format library is not implemented yet
    template<typename ... Args>
    static std::string format(const std::string& format, Args&& ... args)
    {
        return fmt::format(fmt::runtime(format), std::forward<Args>(args)...);
    }
    //
    static std::string ltrim(std::string s);
    static void        ltrim_inplace(std::string& s);
    static std::string rtrim(std::string s);
    static void        rtrim_inplace(std::string& s);
    static std::string trim(std::string s);
    static void        trim_inplace(std::string& s);
    //
    static std::string to_lower(std::string s);
    static char        to_lower(char c);
    static void        to_lower_inplace(std::string& s);
    static std::string to_upper(std::string s);
    static char        to_upper(char c);
    static void        to_upper_inplace(std::string& s);
    //
    static std::string join(const strings_t& ss, const std::string& delimiter);
};

class strcvt
{
public:
    static std::string  wstring_to_utf8(const std::wstring& s);
    static std::wstring utf8_to_wstring(const std::string& s);
};

}
