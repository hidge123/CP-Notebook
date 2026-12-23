#include <gtest/gtest.h>
#include "utils/popcount.hpp"


TEST(TestPopCountFixture, test_popcount)
{
    int res1 = popcount(3);
    int res2 = popcount(1 << 10);
    int res3 = popcount((1 << 10) - 1);

    EXPECT_EQ(res1, 2);
    EXPECT_EQ(res2, 1);
    EXPECT_EQ(res3, 10);
}