#include <gtest/gtest.h>
#include "math/linear_sieve.hpp"
#include <vector>


using namespace std;

namespace
{
vector<int> primes_by_trial_division(int n)
{
    vector<int> primes;
    for (int x = 2; x <= n; ++x)
    {
        bool is_prime = true;
        for (int d = 2; d * d <= x; ++d)
        {
            if (x % d == 0)
            {
                is_prime = false;
                break;
            }
        }

        if (is_prime)
            primes.push_back(x);
    }

    return primes;
}
}

TEST(TestLinearSieveFixture, test_linear_sieve_10)
{
    auto primes = linear_sieve(10);
    vector<int> expected = {2, 3, 5, 7};

    EXPECT_EQ(primes, expected);
}

TEST(TestLinearSieveFixture, test_linear_sieve_boundary)
{
    EXPECT_TRUE(linear_sieve(0).empty());
    EXPECT_TRUE(linear_sieve(1).empty());

    vector<int> expected2 = {2};
    EXPECT_EQ(linear_sieve(2), expected2);

    vector<int> expected3 = {2, 3};
    EXPECT_EQ(linear_sieve(3), expected3);
}

TEST(TestLinearSieveFixture, test_linear_sieve_30)
{
    auto primes = linear_sieve(30);
    vector<int> expected = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29};

    EXPECT_EQ(primes, expected);
}

TEST(TestLinearSieveFixture, test_linear_sieve_matches_naive)
{
    for (int n = 0; n <= 500; ++n)
    {
        EXPECT_EQ(linear_sieve(n), primes_by_trial_division(n)) << "n = " << n;
    }
}

TEST(TestLinearSieveFixture, test_linear_sieve_large)
{
    auto primes = linear_sieve(100000);

    EXPECT_EQ(primes.size(), 9592u);
    EXPECT_EQ(primes.front(), 2);
    EXPECT_EQ(primes.back(), 99991);
}
