/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#include "data_provider_factory.hpp"
#include "stdac/code_generators.hpp"
#include "stdac/exceptions.hpp"
#include "stdac/string_utils.hpp"
#include "parsers/provider_type_parser.hpp"
#ifdef STDAC_PROVIDER_POSTGRESQL
#include "postgres_data_provider.hpp"
#endif
#ifdef STDAC_PROVIDER_SQLSERVER
#include "mssql_data_provider.hpp"
#include "mssql_generators.hpp"
#endif
#ifdef STDAC_PROVIDER_MYSQL
#include "mysql_data_provider.hpp"
#endif

#include <memory>

#define BEGIN_FACTORY(provider_type) \
    switch (provider_type) {

#ifdef STDAC_PROVIDER_POSTGRESQL
#define FACTORY_POSTGRESQL(func) \
    case data_provider_t::postgresql: return func;
#else
#define FACTORY_POSTGRESQL(func)
#endif

#ifdef STDAC_PROVIDER_SQLSERVER
#define FACTORY_SQLSERVER(func) \
    case data_provider_t::sqlserver: return func;
#else
#define FACTORY_SQLSERVER(func)
#endif

#ifdef STDAC_PROVIDER_MYSQL
#define FACTORY_MYSQL(func) \
    case data_provider_t::mysql: return func;
#else
#define FACTORY_MYSQL(func)
#endif
#define END_FACTORY(provider_type) \
    default: \
        throw stdac::exception( \
            strutl::format("Unsupported data provider type: {} ({})", \
                provider_type_parser::to_name(provider_type), \
                static_cast<int>(provider_type) \
            ) \
        ); \
    }


namespace stdac
{

/*
 * data_provider_factory
 */
data_provider_sptr_t data_provider_factory::create(const connection_string_data& cs)
{
    BEGIN_FACTORY(cs.provider_type())
        FACTORY_POSTGRESQL(std::make_shared<postgres_data_provider>(cs))
        FACTORY_SQLSERVER(std::make_shared<mssql_data_provider>(cs))
        FACTORY_MYSQL(std::make_shared<mysql_data_provider>(cs))
    END_FACTORY(cs.provider_type())
}


std::unique_ptr<code_gen_sql> code_gen_factory::create_sql(const data_provider_t type)
{
    BEGIN_FACTORY(type)
        FACTORY_SQLSERVER(std::make_unique<code_gen_mssql>())
    END_FACTORY(type)
}


}
