/*
 ST DAC for C++
 (c) 2023-2026 Serguei Tarassov <serge@arbinada.com>
 */
#include "stdac/reader.hpp"

namespace stdac
{

data_reader::data_reader(data_cursor_ptr_t&& cursor)
    : m_cursor(std::move(cursor))
{}

data_reader::data_reader(data_reader&& src)
{
    m_cursor = std::move(src.m_cursor);
}

data_reader& data_reader::operator =(data_reader&& src)
{
    m_cursor = std::move(src.m_cursor);
    return *this;
}

data_reader::~data_reader()
{}

}