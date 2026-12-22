#pragma once


inline long long quick_power_without_mod(long long base, long long power)
{
    long long res = 1;

    while (power)
    {
        if (power & 1)
            res *= base;

        base *= base;
        power >>= 1;
    }

    return res;    
}

inline long long quick_power_with_mod(long long base, long long power, long long mod)
{
    long long res = 1;

    while (power)
    {
        if (power & 1)
            res = res * base % mod;

        base = base * base % mod;
        power >>= 1;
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