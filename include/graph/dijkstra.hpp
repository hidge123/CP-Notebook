#pragma once

#include <functional>
#include <queue>
#include <utility>
#include <vector>

struct DijkstraNode
{
    long long dist;
    int v;

    bool operator>(const DijkstraNode& other) const
    {
        return dist > other.dist;
    }
};

inline std::vector<long long> dijkstra(int n, int start, const std::vector<std::vector<DijkstraNode>>& adj)
{
    using namespace std;
    using ll = long long;

    const ll INF = 1e18;
    vector<ll> dist(n + 1, INF);
    priority_queue<DijkstraNode, vector<DijkstraNode>, greater<DijkstraNode>> pq;
    dist[start] = 0;
    pq.push({0, start});

    while (!pq.empty())
    {
        auto [d, u] = pq.top();
        pq.pop();

        if (d > dist[u]) continue;

        for (const auto& e : adj[u])
        {
            int v = e.v;
            ll nd = dist[u] + e.dist;

            if (nd < dist[v])
            {
                dist[v] = nd;
                pq.push({nd, v});
            }
        }
    }

    return dist;
}
