/*
 ST DAC for C++
 (c) 2023-2026 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once

#include "data_provider_intf.hpp"

namespace stdac
{

class mysql_data_provider : public data_provider
{
    using base_t = data_provider ;
public:
    explicit mysql_data_provider(const connection_string_data& cs);
    ~mysql_data_provider() override;
public: // data_provider interface
    void open() override;
    void close() override;
    void execute(const std::string& cmd_text) override;

};

}
