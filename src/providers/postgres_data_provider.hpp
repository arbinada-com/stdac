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
    typedef data_provider base_t;
public:
    explicit postgres_data_provider(const connection_string_data& cs);
public: // data_provider interface
    void open() override;
    void close() override;
    void execute(const std::string& cmd_text) override;
    connection_state_t connection_state() const override;
private:
    PGconn* m_connection = nullptr;
};

}
