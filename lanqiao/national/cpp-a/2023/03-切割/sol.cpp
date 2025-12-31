// 蓝桥杯 2023 国赛 C/C++ A 组 · C · 切割
// 把 W×H 长方形切成边长相等、边长至少为 2 的整数正方形且无余料，求最多个数。
// 正方形边长 s 必须同时整除 W、H，即 s | gcd(W,H)；个数 = (W/s)(H/s)，
// 要最大化个数就取满足 s≥2 的最小边长 d（g 的最小素因子）。
// 若 gcd(W,H) < 2 则不存在方案，输出 0。复杂度 O(sqrt(g))，64 位整数。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long W, H;
    cin >> W >> H;

    long long g = gcd(W, H);
    if (g < 2) {
        cout << 0 << "\n";
        return 0;
    }

    // 找 g 的最小大于 1 的因子 d（一定是素因子）
    long long d = g;
    for (long long i = 2; i * i <= g; ++i) {
        if (g % i == 0) {
            d = i;
            break;
        }
    }

    cout << (W / d) * (H / d) << "\n";
    return 0;
}
