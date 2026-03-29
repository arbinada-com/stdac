/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#include "data_provider_factory.hpp"
#include <memory>
#include "stdac/exceptions.hpp"
#include "stdac/string_utils.hpp"
#include "parsers/provider_type_parser.hpp"
#ifdef STDAC_PROVIDER_POSTGRESQL
#include "postgres_data_provider.hpp"
#endif
#ifdef STDAC_PROVIDER_SQLSERVER
#include "mssql_data_provider.hpp"
#endif
#ifdef STDAC_PROVIDER_MYSQL
#include "mysql_data_provider.hpp"
#endif

namespace stdac
{

/*
 * data_provider_factory
 */
data_provider_sptr_t data_provider_factory::create(const connection_string_data& cs)
{
    switch (cs.provider_type())
    {
#ifdef STDAC_PROVIDER_POSTGRESQL
    case data_provider_t::postgresql:
        return std::make_shared<postgres_data_provider>(cs);
#endif
#ifdef STDAC_PROVIDER_SQLSERVER
    case data_provider_t::sqlserver:
        return std::make_shared<mssql_data_provider>(cs);
#endif
#ifdef STDAC_PROVIDER_MYSQL
    case data_provider_t::mysql:
        return std::make_shared<mysql_data_provider>(cs);
#endif
    default:
        break;
    }
    throw stdac::exception(
        strutl::format("Unsupported data provider type: {} ({})",
                         provider_type_parser::to_name(cs.provider_type()),
                         static_cast<int>(cs.provider_type()))
    );
}

}
