/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once

#include <memory>
#include <postgresql/libpq-fe.h>
#include "data_provider_intf.hpp"

namespace stdac
{

class postgres_data_provider : public data_provider
{
    using on_message_event_t = data_provider_event<void, const std::string&>;
    using base_t = data_provider ;
public:
    explicit postgres_data_provider(const connection_string_data& cs);
public: // data_provider interface
    void open() override;
    void close() override;
    void execute(const std::string& cmd_text) override;
public:
    on_message_event_t& on_message() { return m_on_message; }
private:
    PGconn*            m_connection = nullptr;
    on_message_event_t m_on_message;
};

}
