/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once

#include <string>
#include <memory>
#include <functional>
#include "common/connection_strings.hpp"
#include "stdac/connection_state.hpp"

namespace stdac
{

template<typename Signature, typename...Ax>
class data_provider_event
{
private:
    using event_handler_func_t = std::function<Signature(Ax...)>;
    event_handler_func_t m_handler = nullptr;
public:
    void process(Ax... ax) const
    {
        if (m_handler)
        {
            m_handler(ax...);
        }
    }
    void set(event_handler_func_t func)
    {
        m_handler = func;
    }
    bool is_set() const
    {
        return m_handler != nullptr;
    }
};


class data_provider
{
public:
    data_provider() = delete;
    explicit data_provider(const connection_string_data& cs);
    data_provider(const data_provider&) = delete;
    data_provider(data_provider&&) = delete;
    data_provider& operator =(const data_provider&) = delete;
    data_provider& operator =(data_provider&&) = delete;
    virtual ~data_provider() {}
public:
    virtual void open() = 0;
    virtual void close() = 0;
    virtual void execute(const std::string& cmd_text) = 0;
public:
    virtual connection_state_t connection_state() const;
    bool is_open() const;
protected:
    connection_state_t     m_connection_state = connection_state_t::cs_closed;
    connection_string_data m_cs;
};

using data_provider_sptr_t = std::shared_ptr<data_provider>;

}
