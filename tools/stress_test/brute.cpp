// 这个文件是暴力解法

#include <iostream>


using namespace std;

void solve(void)
{
    // 这里写暴力解法
    // 下面以求一个数的幂来演示

    using ll = long long;

    ll base, power, mod;
    cin >> base >> power >> mod;

    ll res = 1 % mod;
    base = base % mod;
    while (power)
    {
        res = res * base % mod;
        power--;
    }
    
    cout << res << "\n";
}

int main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;   // 如果是单个用例，注释掉这一行

    while (t--)
    {
        solve();
    }
}
