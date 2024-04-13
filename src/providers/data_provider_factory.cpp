/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#include "data_provider_factory.hpp"
#include <memory>
#include "stdac/exceptions.hpp"
#include "utils/string_utils.hpp"
#include "parsers/provider_type_parser.hpp"
#include "postgres_data_provider.hpp"
#include "mssql_data_provider.hpp"

namespace stdac
{

/*
 * data_provider_factory
 */
data_provider_sptr_t data_provider_factory::create(const connection_string_data& cs)
{
    switch (cs.provider_type())
    {
    case data_provider_t::postgresql:
        return std::make_shared<postgres_data_provider>(cs);
    case data_provider_t::sqlserver:
        return std::make_shared<mssql_data_provider>(cs);
    default:
        throw stdac::exception(
            strutils::format("Unsupported data provider type: {} ({})",
                             provider_type_parser::to_name(cs.provider_type()),
                             static_cast<int>(cs.provider_type()))
        );
    }
}

}
