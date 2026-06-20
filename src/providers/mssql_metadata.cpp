/*
 ST DAC for C++
 (c) 2023-2026 Serguei Tarassov <serge@arbinada.com>
 */
#include "common/common.hpp"
#include "mssql_metadata.hpp"
#include "stdac/string_utils.hpp"

namespace stdac::meta
{

/*
 * Specific SQL data type mappings
 */
std::string sql_data_type_mapper_mssql::to_sql(const sql_type_t& type) const
{
    switch(type)
    {
        case sql_type_t::st_blob:      return "VARBINARY(MAX)";
        case sql_type_t::st_bool:      return "BIT";
        case sql_type_t::st_bytes:     return "VARBINARY";
        case sql_type_t::st_json:      return "NVARCHAR(MAX)";
        case sql_type_t::st_money:     return "MONEY";
        case sql_type_t::st_string:    return "NVARCHAR";
        case sql_type_t::st_text:      return "NVARCHAR(MAX)";
        case sql_type_t::st_timestamp: return "DATETIME2";
        case sql_type_t::st_wstring:   return "NVARCHAR";
        case sql_type_t::st_xml:       return "XML";
        default:                       return sql_data_type_mapper::to_sql(type);
    }
}

}