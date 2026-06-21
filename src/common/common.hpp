/*
 ST DAC for C++
 (c) 2023-2024 Serguei Tarassov <serge@arbinada.com>

 Internal commonly used definitions
 */
#pragma once

namespace stdac
{

/* Required for predefined handler signatures when not all params are used */
template<class T> void ignore_param( const T& ) { }

}
