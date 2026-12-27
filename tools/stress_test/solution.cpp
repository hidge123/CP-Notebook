// 这个文件是待测的解法

#include <iostream>


using namespace std;

void solve(void)
{
    // 这里写具体解法
    // 下面以求一个数的幂来演示

    using ll = long long;

    ll base, power, mod;
    cin >> base >> power >> mod;

    auto quick_power = [mod](ll base, ll power) -> ll
    {
        base %= mod;
        if (base < 0)
            base += mod;

        long long res = 1 % mod;

        while (power > 0)
        {
            if (power & 1)
                res = res * base % mod;

            power >>= 1;
            if (power)
                base = base * base % mod;
        }

        return res;    
    };
    
    ll res = quick_power(base, power);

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