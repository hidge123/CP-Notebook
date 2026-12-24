#include <gtest/gtest.h>
#include "math/quick_power.hpp"


using ll = long long;

TEST(TestQuickPowerFixture, test_quick_power_without_mod)
{
    ll res = quick_power(2, 10);

    EXPECT_EQ(res, 1024);
    EXPECT_EQ(quick_power(2, 0), 1);
    EXPECT_EQ(quick_power(0, 0), 1);
    EXPECT_EQ(quick_power(0, 10), 0);
    EXPECT_EQ(quick_power(1, 100), 1);
    EXPECT_EQ(quick_power(2, 62), 1LL << 62);
    EXPECT_EQ(quick_power(-2, 3), -8);
    EXPECT_EQ(quick_power(-2, 4), 16);
}

TEST(TestQuickPowerFixture, test_quick_power_with_mod)
{
    ll res = quick_power(2, 10, 10);

    EXPECT_EQ(res, 4);
    EXPECT_EQ(quick_power(2, 0, 7), 1);
    EXPECT_EQ(quick_power(0, 0, 7), 1);
    EXPECT_EQ(quick_power(0, 10, 7), 0);
    EXPECT_EQ(quick_power(10, 9, 7), 6);
    EXPECT_EQ(quick_power(2, 0, 1), 0);
    EXPECT_EQ(quick_power(2, 1000, 1), 0);
    EXPECT_EQ(quick_power(-3, 2, 7), 2);
    EXPECT_EQ(quick_power(-3, 3, 7), 1);
    EXPECT_EQ(quick_power(2, 1000000006, 1000000007), 1);
}

TEST(TestQuickPowerFixture, test_quick_power_matches_naive)
{
    for (ll base = 0; base <= 20; ++base)
    {
        ll expected = 1;
        for (int power = 0; power <= 10; ++power)
        {
            EXPECT_EQ(quick_power(base, power), expected);
            expected *= base;
        }
    }

    const ll mod = 1000000007;
    for (ll base = 0; base <= 20; ++base)
    {
        for (int power = 0; power <= 10; ++power)
        {
            ll expected = 1;
            for (int i = 0; i < power; ++i)
                expected = expected * base % mod;

            EXPECT_EQ(quick_power(base, power, mod), expected);
        }
    }
}
