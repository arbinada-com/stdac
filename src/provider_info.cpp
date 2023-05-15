/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#include "provider_info.hpp"
#include "utils/locale_utils.hpp"

namespace stdac
{

provider_info::provider_info(const std::wstring& name)
{
    m_name = utf16cvt().to_utf8(name);
}

provider_info::provider_info(const std::string& name)
    : m_name(name)
{
}

}
