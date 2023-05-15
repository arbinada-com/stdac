/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#include "data_providers.hpp"
#include "utils/string_utils.hpp"

namespace stdac
{

/*
 * provider_info
 */

data_provider_t provider_info::parse(const std::string& provider_name)
{
    std::string name_lc = strutils::to_lower(provider_name);
    if (name_lc == "mssql")
        return data_provider_t::mssql;
    else if (name_lc == "postgresql")
        return data_provider_t::postgresql;
    return data_provider_t::unknown;
}

}
