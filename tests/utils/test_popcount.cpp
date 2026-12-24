#include <gtest/gtest.h>
#include "utils/popcount.hpp"
#include <cstdint>
#include <limits>


TEST(TestPopCountFixture, test_popcount)
{
    int res1 = popcount(3);
    int res2 = popcount(1 << 10);
    int res3 = popcount((1 << 10) - 1);

    EXPECT_EQ(res1, 2);
    EXPECT_EQ(res2, 1);
    EXPECT_EQ(res3, 10);
}

TEST(TestPopCountFixture, test_popcount_boundary)
{
    using u64 = std::uint64_t;
    constexpr u64 MAX = std::numeric_limits<u64>::max();

    EXPECT_EQ(popcount(u64{0}), 0);
    EXPECT_EQ(popcount(u64{1}), 1);
    EXPECT_EQ(popcount(u64{1} << 63), 1);
    EXPECT_EQ(popcount(MAX), 64);
    EXPECT_EQ(popcount(MAX - 1), 63);
    EXPECT_EQ(popcount(MAX >> 1), 63);
    EXPECT_EQ(popcount(0xAAAAAAAAAAAAAAAAULL), 32);
    EXPECT_EQ(popcount(0x5555555555555555ULL), 32);
    EXPECT_EQ(popcount(0x8000000000000001ULL), 2);
}

TEST(TestPopCountFixture, test_popcount_powers_of_two)
{
    using u64 = std::uint64_t;

    for (int bit = 0; bit < 64; ++bit)
        EXPECT_EQ(popcount(u64{1} << bit), 1) << "bit = " << bit;
}
