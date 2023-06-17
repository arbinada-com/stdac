/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#include "data_providers.hpp"
#include <map>
//#include <fmt/format.h>
#include "utils/locale_utils.hpp"
#include "utils/string_utils.hpp"
#include "stdac/exceptions.hpp"

namespace stdac
{

/*
 * provider_info
 */
provider_info::rules_t provider_info::m_rules = []
{
    rules_t rules;
    rules.emplace("MSSQL", data_provider_t::sqlserver);
    rules.emplace("SQLSERVER", data_provider_t::sqlserver);
    rules.emplace("POSTGRES", data_provider_t::postgresql);
    rules.emplace("POSTGRESQL", data_provider_t::postgresql);
    return rules;
}();

provider_info::provider_info(const data_provider_t provider_type)
    : m_provider_type(provider_type)
{
    if (m_provider_type == data_provider_t::unknown)
        throw stdac::exception("Data provider type is unknown");
    m_name = to_name(provider_type);
}

provider_info::provider_info(const std::wstring& name)
    : provider_info(utf16cvt().to_utf8(name))
{}

provider_info::provider_info(const std::string& name)
    : m_name(name)
{
    m_provider_type = parse(m_name);
    if (m_provider_type == data_provider_t::unknown)
        throw stdac::exception("Unsupported data provider: {}", m_name);
}

data_provider_t provider_info::parse(const std::string& provider_name)
{
    auto rule = m_rules.find(strutils::to_upper(provider_name));
    if (rule != m_rules.end())
        return rule->second;
    return data_provider_t::unknown;
}

std::string provider_info::to_name(const data_provider_t provider_type)
{
    switch(provider_type)
    {
    case stdac::data_provider_t::sqlserver:
        return "SQLServer";
    case stdac::data_provider_t::mysql:
        return "MySQL";
    case stdac::data_provider_t::oracle:
        return "Oracle";
    case stdac::data_provider_t::postgresql:
        return "PostgreSQL";
    default:
        return "";
    }
}


}
