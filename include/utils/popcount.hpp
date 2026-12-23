#pragma once

#include <cstdint>


inline int popcount(std::uint64_t x)
{
    int cnt = 0;
    while (x)
    {
        x &= x - 1;
        cnt++;
    }

    return cnt;
}