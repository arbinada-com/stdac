#include "provider_type_parser.hpp"
#include "stdac/string_utils.hpp"
#include "utils/locale_utils.hpp"

namespace stdac
{

/*
 * provider_type_parser
 */

provider_type_parser::rules_t provider_type_parser::m_rules = []
{
    rules_t rules;
    rules.emplace("MYSQL", data_provider_t::mysql);
    rules.emplace("MSSQL", data_provider_t::sqlserver);
    rules.emplace("SQL SERVER", data_provider_t::sqlserver);
    rules.emplace("SQLSERVER", data_provider_t::sqlserver);
    rules.emplace("POSTGRES", data_provider_t::postgresql);
    rules.emplace("POSTGRESQL", data_provider_t::postgresql);
    return rules;
}();

provider_type_parser::provider_type_parser()
{}

data_provider_t provider_type_parser::parse(const std::wstring& provider_name)
{
    return parse(utf16cvt().to_utf8(provider_name));
}

data_provider_t provider_type_parser::parse(const std::string& provider_name)
{
    auto rule = m_rules.find(strutl::to_upper(provider_name));
    if (rule != m_rules.end())
        return rule->second;
    return data_provider_t::unknown;
}

std::string provider_type_parser::to_name(const data_provider_t provider_type)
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
        return "Unknown";
    }
}



}
