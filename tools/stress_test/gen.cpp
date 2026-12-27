// 这个文件是数据生成器的模板

#include <iostream>
#include <random>


using namespace std;

void gen(mt19937& rng)
{
    // 在这里写生成器的逻辑
    // 下面以求一个数的幂为示例

    using ll = long long;

    uniform_int_distribution<int> time_dist(1, 10);
    uniform_int_distribution<ll> base_dist(1, 1e18);
    uniform_int_distribution<int> power_dist(1, 100);
    ll mod = 998244353;

    int times = time_dist(rng);
    cout << times << "\n";

    for (int i = 0; i < times; i++)
    {
        ll base = base_dist(rng);
        int power = power_dist(rng);
        cout << base << " " << power << " " << mod << "\n";
    }
}

int main(int argc, char* argv[])
{
    unsigned seed = argc > 1 ? std::stoul(argv[1]) : 1;

    mt19937 rng(seed);

    gen(rng);

    cout << '\n';
}