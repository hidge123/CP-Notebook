#include <gtest/gtest.h>
#include "graph/floyd.hpp"
#include <vector>


using namespace std;
using ll = long long;

namespace
{
const int INF_INT = 1'000'000'000;
const ll INF_LL = 1'000'000'000'000'000'000LL;

vector<vector<int>> make_int_dist(int n)
{
    vector<vector<int>> dist(n, vector<int>(n, INF_INT));
    for (int i = 0; i < n; ++i)
        dist[i][i] = 0;

    return dist;
}

vector<vector<ll>> make_ll_dist(int n)
{
    vector<vector<ll>> dist(n, vector<ll>(n, INF_LL));
    for (int i = 0; i < n; ++i)
        dist[i][i] = 0;

    return dist;
}
}

TEST(TestFloydFixture, test_floyd_int)
{
    auto dist = make_int_dist(4);
    dist[0][1] = 5;
    dist[0][3] = 10;
    dist[1][2] = 3;
    dist[2][3] = 1;
    dist[3][1] = 2;

    floyd_int(4, dist);

    vector<vector<int>> expected = {
        {0, 5, 8, 9},
        {INF_INT, 0, 3, 4},
        {INF_INT, 3, 0, 1},
        {INF_INT, 2, 5, 0},
    };

    EXPECT_EQ(dist, expected);
}

TEST(TestFloydFixture, test_floyd_int_disconnected)
{
    auto dist = make_int_dist(3);
    dist[0][1] = 7;

    floyd_int(3, dist);

    vector<vector<int>> expected = {
        {0, 7, INF_INT},
        {INF_INT, 0, INF_INT},
        {INF_INT, INF_INT, 0},
    };

    EXPECT_EQ(dist, expected);
}

TEST(TestFloydFixture, test_floyd_int_negative_edge)
{
    auto dist = make_int_dist(3);
    dist[0][1] = 4;
    dist[0][2] = 5;
    dist[2][1] = -3;

    floyd_int(3, dist);

    vector<vector<int>> expected = {
        {0, 2, 5},
        {INF_INT, 0, INF_INT},
        {INF_INT, -3, 0},
    };

    EXPECT_EQ(dist, expected);
}

TEST(TestFloydFixture, test_floyd_int_boundary)
{
    vector<vector<int>> empty;
    floyd_int(0, empty);
    EXPECT_TRUE(empty.empty());

    auto dist = make_int_dist(2);
    dist[0][1] = 0;
    floyd_int(2, dist);

    vector<vector<int>> expected = {
        {0, 0},
        {INF_INT, 0},
    };

    EXPECT_EQ(dist, expected);
}

TEST(TestFloydFixture, test_floyd_ll)
{
    auto dist = make_ll_dist(3);
    dist[0][1] = 400'000'000'000'000'000LL;
    dist[1][2] = 500'000'000'000'000'000LL;
    dist[0][2] = 950'000'000'000'000'000LL;

    floyd_ll(3, dist);

    vector<vector<ll>> expected = {
        {0, 400'000'000'000'000'000LL, 900'000'000'000'000'000LL},
        {INF_LL, 0, 500'000'000'000'000'000LL},
        {INF_LL, INF_LL, 0},
    };

    EXPECT_EQ(dist, expected);
}

TEST(TestFloydFixture, test_floyd_ll_negative_edge)
{
    auto dist = make_ll_dist(3);
    dist[0][1] = 10;
    dist[1][2] = 20;
    dist[0][2] = 100;
    dist[2][1] = -15;

    floyd_ll(3, dist);

    vector<vector<ll>> expected = {
        {0, 10, 30},
        {INF_LL, 0, 20},
        {INF_LL, -15, 0},
    };

    EXPECT_EQ(dist, expected);
}
