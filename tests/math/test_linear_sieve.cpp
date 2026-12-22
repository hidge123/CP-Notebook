#include <gtest/gtest.h>
#include "math/linear_sieve.hpp"
#include <vector>


using namespace std;

TEST(TestLinearSieveFixture, test_linear_sieve_10)
{
    auto primes = linear_sieve(10);
    vector<int> expected = {2, 3, 5, 7};

    EXPECT_EQ(primes, expected);
}