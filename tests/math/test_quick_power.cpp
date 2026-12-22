#include <gtest/gtest.h>
#include "math/quick_power.hpp"


using ll = long long;

TEST(TestQuickPowerFixture, test_quick_power_without_mod)
{
    ll res = quick_power(2, 10);

    EXPECT_EQ(res, 1024);
}

TEST(TestQuickPowerFixture, test_quick_power_with_mod)
{
    ll res = quick_power(2, 10, 10);

    EXPECT_EQ(res, 4);
}