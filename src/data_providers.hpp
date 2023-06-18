/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once

#include <string>
#include <map>
#include "common/common.hpp"

namespace stdac
{

class data_provider
{
public:
    data_provider() = delete;
//    explicit data_provider(const connection_string_parser& cs);
    data_provider(const data_provider&) = delete;
    data_provider(data_provider&&) = delete;
    data_provider& operator =(const data_provider&) = delete;
    data_provider& operator =(data_provider&&) = delete;
    virtual ~data_provider() {}
};

}
