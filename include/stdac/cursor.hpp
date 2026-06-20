/*
 ST DAC for C++
 (c) 2023-2025 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once

#include <memory>
#include <atomic>
#include <random>

#include "stdac/dataset.hpp"


namespace stdac
{

class data_cursor_base
{
public:
        const std::size_t default_fetch_rows = 25;
public:
        data_cursor_base() {}
        data_cursor_base(const data_cursor_base&) = delete;
        data_cursor_base& operator =(const data_cursor_base&) = delete;
        data_cursor_base(data_cursor_base&&) = delete;
        data_cursor_base& operator =(data_cursor_base&&) = delete;
        virtual ~data_cursor_base() {}
public:
        virtual void open() = 0;
        virtual void close() = 0;
        virtual bool read() = 0;
        virtual datarow& data();
public:
        virtual std::size_t fetch_rows() const;
        virtual void fetch_rows(const std::size_t value);
protected:
        const dataset::size_type nrow = -1;
protected:
        std::string make_name();
        const std::string& name() const { return m_name; }
protected:
        dataset m_ds;
        dataset::size_type m_curr_row = nrow;
        std::atomic_size_t m_fetch_rows = default_fetch_rows;
        std::string m_name;
private:
        std::random_device m_device;
        std::default_random_engine m_engine;
};

typedef std::unique_ptr<data_cursor_base> data_cursor_ptr_t;

}