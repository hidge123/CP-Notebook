#pragma once

#include <vector>
#include <algorithm>

inline void floyd_int(int n, std::vector<std::vector<int>>& dist)
{
    using namespace std;

    const int INF = 1e9;

    for (int k = 0; k < n; ++k)
    {
        for (int i = 0; i < n; ++i)
        {
            for (int j = 0; j < n; ++j)
            {
                if (dist[i][k] < INF && dist[k][j] < INF) 
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
            }
        }
    }
}

inline void floyd_ll(int n, std::vector<std::vector<long long>>& dist)
{
    using namespace std;
    using ll = long long;

    const ll INF = 1e18;

    for (int k = 0; k < n; ++k)
    {
        for (int i = 0; i < n; ++i)
        {
            for (int j = 0; j < n; ++j)
            {
                if (dist[i][k] < INF && dist[k][j] < INF) 
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
            }
        }
    }
}
