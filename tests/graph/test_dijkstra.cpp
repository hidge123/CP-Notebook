#include <gtest/gtest.h>
#include "graph/dijkstra.hpp"
#include "graph/floyd.hpp"
#include <random>
#include <vector>


using namespace std;
using ll = long long;

namespace
{
const ll INF = 1'000'000'000'000'000'000LL;

vector<vector<DijkstraNode>> make_adj(int n)
{
    return vector<vector<DijkstraNode>>(n + 1);
}

void add_edge(vector<vector<DijkstraNode>>& adj, int u, int v, ll w)
{
    adj[u].push_back({w, v});
}
}

TEST(TestDijkstraFixture, test_simple_graph)
{
    auto adj = make_adj(5);
    add_edge(adj, 1, 2, 2);
    add_edge(adj, 1, 3, 4);
    add_edge(adj, 2, 3, 1);
    add_edge(adj, 2, 4, 7);
    add_edge(adj, 3, 4, 3);
    add_edge(adj, 3, 5, 10);
    add_edge(adj, 4, 5, 1);

    vector<ll> expected = {INF, 0, 2, 3, 6, 7};
    EXPECT_EQ(dijkstra(5, 1, adj), expected);
}

TEST(TestDijkstraFixture, test_other_start_vertex)
{
    auto adj = make_adj(5);
    add_edge(adj, 1, 2, 2);
    add_edge(adj, 1, 3, 4);
    add_edge(adj, 2, 3, 1);
    add_edge(adj, 2, 4, 7);
    add_edge(adj, 3, 4, 3);
    add_edge(adj, 3, 5, 10);
    add_edge(adj, 4, 5, 1);

    vector<ll> expected = {INF, INF, 0, 1, 4, 5};
    EXPECT_EQ(dijkstra(5, 2, adj), expected);
}

TEST(TestDijkstraFixture, test_disconnected_graph)
{
    auto adj = make_adj(4);
    add_edge(adj, 1, 2, 5);
    add_edge(adj, 2, 3, 6);

    vector<ll> expected = {INF, 0, 5, 11, INF};
    EXPECT_EQ(dijkstra(4, 1, adj), expected);

    vector<ll> expected_from_4 = {INF, INF, INF, INF, 0};
    EXPECT_EQ(dijkstra(4, 4, adj), expected_from_4);
}

TEST(TestDijkstraFixture, test_parallel_edges_and_zero_weight)
{
    auto adj = make_adj(3);
    add_edge(adj, 1, 2, 5);
    add_edge(adj, 1, 2, 1);
    add_edge(adj, 1, 3, 4);
    add_edge(adj, 2, 3, 0);

    vector<ll> expected = {INF, 0, 1, 1};
    EXPECT_EQ(dijkstra(3, 1, adj), expected);
}

TEST(TestDijkstraFixture, test_single_vertex)
{
    auto adj = make_adj(1);

    vector<ll> expected = {INF, 0};
    EXPECT_EQ(dijkstra(1, 1, adj), expected);
}

TEST(TestDijkstraFixture, test_large_weights)
{
    auto adj = make_adj(3);
    add_edge(adj, 1, 2, 4'000'000'000LL);
    add_edge(adj, 2, 3, 5'000'000'000LL);
    add_edge(adj, 1, 3, 10'000'000'000LL);

    vector<ll> expected = {INF, 0, 4'000'000'000LL, 9'000'000'000LL};
    EXPECT_EQ(dijkstra(3, 1, adj), expected);
}

TEST(TestDijkstraFixture, test_matches_floyd)
{
    const int n = 6;
    mt19937 rng(123456);

    vector<vector<DijkstraNode>> adj = make_adj(n);
    vector<vector<ll>> matrix(n + 1, vector<ll>(n + 1, INF));
    for (int i = 0; i <= n; ++i)
        matrix[i][i] = 0;

    for (int u = 1; u <= n; ++u)
    {
        for (int v = 1; v <= n; ++v)
        {
            if (u == v || rng() % 3 != 0)
                continue;

            ll w = rng() % 20;
            add_edge(adj, u, v, w);
            matrix[u][v] = min(matrix[u][v], w);
        }
    }

    for (int start = 1; start <= n; ++start)
    {
        auto expected = matrix;
        floyd_ll(n + 1, expected);

        auto actual = dijkstra(n, start, adj);
        for (int v = 1; v <= n; ++v)
            EXPECT_EQ(actual[v], expected[start][v]) << "start = " << start << ", v = " << v;
    }
}
