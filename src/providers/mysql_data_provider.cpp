/*
 ST DAC for C++
 (c) 2023-2026 Serguei Tarassov <serge@arbinada.com>
 */
#include "stdac/exceptions.hpp"
#include "mysql_data_provider.hpp"

namespace stdac
{

mysql_data_provider::mysql_data_provider(const connection_string_data &cs)
    : base_t(cs)
{}

mysql_data_provider::~mysql_data_provider()
{}

void mysql_data_provider::open()
{
    throw not_implemented_exception();
}

void mysql_data_provider::close()
{
    throw not_implemented_exception();
}

void mysql_data_provider::execute(const std::string &cmd_text)
{
    throw not_implemented_exception();
}

}