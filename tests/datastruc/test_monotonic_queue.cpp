#include <gtest/gtest.h>
#include "datastruc/monotonic_queue.hpp"
#include <algorithm>
#include <cstddef>
#include <vector>


using namespace std;

namespace
{
struct Node
{
    int val;
    int idx;
};

vector<int> sliding_window_extreme(const vector<int>& arr, int k, bool maximum)
{
    vector<int> result;
    result.reserve(arr.size());

    for (int i = 0; i < static_cast<int>(arr.size()); ++i)
    {
        int begin = max(0, i - k + 1);
        int best = arr[begin];
        for (int j = begin; j <= i; ++j)
        {
            if (maximum)
                best = max(best, arr[j]);
            else
                best = min(best, arr[j]);
        }
        result.push_back(best);
    }

    return result;
}
}

TEST(TestMonotonicQueueFixture, test_int_type)
{
    int arr[] = {1, 3, -1, -3, -2, 3, 6, 7};
    int expected[] = {1, 3, 3, 3, -1, 3, 6, 7};
    int k = 3; // 窗口大小

    auto is_outdated = [k](Node incoming, Node front)
    {
        if (incoming.idx - front.idx >= k)
            return true;
        else
            return false;
    };

    auto is_better = [](Node incoming, Node back)
    {
        if (incoming.val >= back.val)
            return true;
        else 
            return false;
    };

    MonotonicQueue<Node, decltype(is_outdated), decltype(is_better)> mono_q(is_outdated, is_better);

    for (int i = 0; i < 8; i++)
    {
        mono_q.push({arr[i], i});
        EXPECT_EQ(mono_q.front().val, expected[i]);
        EXPECT_FALSE(mono_q.empty());
        EXPECT_LE(mono_q.size(), static_cast<size_t>(k));
    }
}

TEST(TestMonotonicQueueFixture, test_empty_size_clear)
{
    auto is_outdated = [](Node, Node)
    {
        return false;
    };

    auto is_better = [](Node incoming, Node back)
    {
        return incoming.val >= back.val;
    };

    using Queue = MonotonicQueue<Node, decltype(is_outdated), decltype(is_better)>;
    Queue mono_q(is_outdated, is_better);

    EXPECT_TRUE(mono_q.empty());
    EXPECT_EQ(mono_q.size(), 0u);

    mono_q.push({1, 0});
    EXPECT_FALSE(mono_q.empty());
    EXPECT_EQ(mono_q.size(), 1u);
    EXPECT_EQ(mono_q.front().val, 1);

    const Queue& const_q = mono_q;
    EXPECT_FALSE(const_q.empty());
    EXPECT_EQ(const_q.size(), 1u);
    EXPECT_EQ(const_q.front().val, 1);

    mono_q.push({2, 1});
    EXPECT_EQ(mono_q.size(), 1u);
    EXPECT_EQ(mono_q.front().val, 2);

    mono_q.push({0, 2});
    EXPECT_EQ(mono_q.size(), 2u);
    EXPECT_EQ(mono_q.front().val, 2);

    mono_q.clear();
    EXPECT_TRUE(mono_q.empty());
    EXPECT_EQ(mono_q.size(), 0u);

    mono_q.push({7, 3});
    EXPECT_FALSE(mono_q.empty());
    EXPECT_EQ(mono_q.size(), 1u);
    EXPECT_EQ(mono_q.front().val, 7);
}

TEST(TestMonotonicQueueFixture, test_sliding_window_minimum)
{
    int arr[] = {1, 3, -1, -3, -2, 3, 6, 7};
    int expected[] = {1, 1, -1, -3, -3, -3, -2, 3};
    int k = 3;

    auto is_outdated = [k](Node incoming, Node front)
    {
        return incoming.idx - front.idx >= k;
    };

    auto is_better = [](Node incoming, Node back)
    {
        return incoming.val <= back.val;
    };

    MonotonicQueue<Node, decltype(is_outdated), decltype(is_better)> mono_q(is_outdated, is_better);

    for (int i = 0; i < 8; i++)
    {
        mono_q.push({arr[i], i});
        EXPECT_EQ(mono_q.front().val, expected[i]);
    }
}

TEST(TestMonotonicQueueFixture, test_sliding_window_matches_bruteforce)
{
    vector<vector<int>> arrays = {
        {1, 3, -1, -3, -2, 3, 6, 7},
        {5, 5, 5, 5},
        {1, 2, 3, 4, 5},
        {5, 4, 3, 2, 1},
        {4, -2, 7, 0, 3, -5, 9, 1, 1, 8},
    };

    for (const auto& arr : arrays)
    {
        for (int k = 1; k <= static_cast<int>(arr.size()) + 2; ++k)
        {
            auto is_outdated = [k](Node incoming, Node front)
            {
                return incoming.idx - front.idx >= k;
            };

            auto is_max_better = [](Node incoming, Node back)
            {
                return incoming.val >= back.val;
            };

            auto is_min_better = [](Node incoming, Node back)
            {
                return incoming.val <= back.val;
            };

            auto max_expected = sliding_window_extreme(arr, k, true);
            auto min_expected = sliding_window_extreme(arr, k, false);

            MonotonicQueue<Node, decltype(is_outdated), decltype(is_max_better)> max_q(is_outdated, is_max_better);
            MonotonicQueue<Node, decltype(is_outdated), decltype(is_min_better)> min_q(is_outdated, is_min_better);

            for (int i = 0; i < static_cast<int>(arr.size()); ++i)
            {
                max_q.push({arr[i], i});
                min_q.push({arr[i], i});

                EXPECT_EQ(max_q.front().val, max_expected[i]) << "k = " << k << ", i = " << i;
                EXPECT_EQ(min_q.front().val, min_expected[i]) << "k = " << k << ", i = " << i;
                EXPECT_FALSE(max_q.empty());
                EXPECT_FALSE(min_q.empty());
                EXPECT_LE(max_q.size(), static_cast<size_t>(k));
                EXPECT_LE(min_q.size(), static_cast<size_t>(k));
            }
        }
    }
}

TEST(TestMonotonicQueueFixture, test_equal_values)
{
    int arr[] = {5, 5, 5};
    int expected[] = {5, 5, 5};
    int k = 2;

    auto is_outdated = [k](Node incoming, Node front)
    {
        return incoming.idx - front.idx >= k;
    };

    auto is_better = [](Node incoming, Node back)
    {
        return incoming.val >= back.val;
    };

    MonotonicQueue<Node, decltype(is_outdated), decltype(is_better)> mono_q(is_outdated, is_better);

    for (int i = 0; i < 3; i++)
    {
        mono_q.push({arr[i], i});
        EXPECT_EQ(mono_q.front().val, expected[i]);
        EXPECT_EQ(mono_q.size(), 1u);
    }
}
