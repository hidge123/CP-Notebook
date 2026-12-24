#pragma once

#include <vector>


inline std::vector<int> linear_sieve(int n)
{
    using namespace std;

    vector<int> primes;
    vector<bool> is_comp(n + 1, false);

    for (int i = 2; i <= n; i++)
    {
        if (!is_comp[i])
        {
            primes.push_back(i);
        }

        for (int p : primes)
        {
            if (1LL * p * i > n) break;

            is_comp[p * i] = true;

            if (i % p == 0) break;
        }
    }

    return primes;
}
