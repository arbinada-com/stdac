/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once

#if defined(__MACHINEX86_X64) || defined(__x86_64__) || defined(__i386__)
    #define __STDAC_X86_X64_OR_I386
#endif

#if defined(WIN32) || defined(WIN64)
    #define __STDAC_WINDOWS
#elif defined(__linux__)
    #define __STDAC_LINUX
#else
    #error Unsupported platform
#endif

#if defined(__STDAC_WINDOWS)
    #define __STDAC_WCHAR_SIZE 2
#elif defined(__STDAC_LINUX)
    #define __STDAC_WCHAR_SIZE 4
    #define __STDAC_USE_ICONV
#else
    #error wchar_t size unknown
#endif

//
// Warning suppression
#if defined(_MSC_VER)
    #define DISABLE_WARNING_PUSH           __pragma(warning(push))
    #define DISABLE_WARNING_POP            __pragma(warning(pop))
    #define DISABLE_WARNING(warningNumber) __pragma(warning(disable: warningNumber))

    #define DISABLE_WARNING_UNREFERENCED_FORMAL_PARAMETER    DISABLE_WARNING(4100)
    // other warnings to deactivate...
#elif defined(__GNUC__) || defined(__clang__)
    #define DO_PRAGMA(X) _Pragma(#X)
    #define DISABLE_WARNING_PUSH           DO_PRAGMA(GCC diagnostic push)
    #define DISABLE_WARNING_POP            DO_PRAGMA(GCC diagnostic pop)
    #define DISABLE_WARNING(warningName)   DO_PRAGMA(GCC diagnostic ignored #warningName)

    #define DISABLE_WARNING_UNREFERENCED_FORMAL_PARAMETER    DISABLE_WARNING(-Wunused-parameter)
    // other warnings to deactivate...
#else
    #error Unsupported compiler
#endif
