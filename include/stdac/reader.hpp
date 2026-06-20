/*
 ST DAC for C++
 (c) 2023-2025 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once

#include "stdac/dataset.hpp"
#include "stdac/cursor.hpp"

namespace stdac
{

class data_reader
{
public:
        data_reader() = delete;
        explicit data_reader(data_cursor_ptr_t&& cursor);
        data_reader(const data_cursor_base&) = delete;
        data_reader& operator =(const data_reader&) = delete;
        data_reader(data_reader&& src);
        data_reader& operator =(data_reader&& src);
        ~data_reader();
public:
        bool read();
        datarow& data();
        const datarow& data() const;
public:
        std::size_t fetch_rows() const;
        void fetch_rows(const std::size_t value);
private:
        void close() noexcept;
private:
        data_cursor_ptr_t m_cursor;
};


using data_reader_ptr_t = std::unique_ptr<data_reader>;

}