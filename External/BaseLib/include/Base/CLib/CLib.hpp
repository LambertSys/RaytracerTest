#pragma once
#include "../Types.hpp"

namespace base::clib
{
    void* Memcpy(void* destination, void const* source, usize size);

    usize Strlen(const char* str);

    float Log2f(float value);
    double Log2(double value);

    bool IsDigit(char value);
}