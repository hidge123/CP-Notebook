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

/*
注意k必须放在最外层循环

因为 Floyd 算法的本质是按“中转点集合的阶段”做动态规划，只有把 k 放在最外层，才能保证更新 
dist[i][j] 时用到的 dist[i][k] 和 dist[k][j] 已经包含了所有编号小于 k 的中转点。

Floyd 完整三维状态定义是：
dp[k][i][j] = 只允许经过节点集合 {0, 1, ..., k-1\} 作为中间点时，从 i 到 j 的最短路径

状态转移方程只会用到上k-1的状态，所以采用滚动数组维护，同样要求k必须放在最外层
*/