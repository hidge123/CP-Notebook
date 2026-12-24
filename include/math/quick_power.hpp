#pragma once

#include <cassert>


inline long long quick_power_without_mod(long long base, long long power)
{
    assert(power >= 0);

    long long res = 1;

    while (power > 0)
    {
        if (power & 1)
            res *= base;

        power >>= 1;
        if (power)
            base *= base;
    }

    return res;    
}

inline long long quick_power_with_mod(long long base, long long power, long long mod)
{
    assert(power >= 0);
    assert(mod > 0);

    base %= mod;
    if (base < 0)
        base += mod;

    long long res = 1 % mod;

    while (power > 0)
    {
        if (power & 1)
            res = res * base % mod;

        power >>= 1;
        if (power)
            base = base * base % mod;
    }

    return res;    
}

inline long long quick_power(long long base, long long power, long long mod = 0)
{
    if (mod == 0)
        return quick_power_without_mod(base, power);
    else
        return quick_power_with_mod(base, power, mod);
}
