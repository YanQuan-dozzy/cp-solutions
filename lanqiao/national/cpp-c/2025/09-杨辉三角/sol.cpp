// 蓝桥杯 2025 国赛 C/C++ C 组 · I · 杨辉三角
// 题意：f(x) 为数字 x 在杨辉三角中出现的次数；统计 [2,n] 内各 f(x) 值分别有多少个数。
// 做法：枚举杨辉三角各行组合数 C(r,k)，不超过 n 的计入对应 f；对称位置贡献 2，正中贡献 1。
//       最后按 f 值分组计数输出。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> f(n + 1, 0);

    for (int r = 2; r <= n; ++r) {
        f[r] += (r == 2 ? 1 : 2);  // C(r,1) 与对称位
        long long c2 = 1LL * r * (r - 1) / 2;
        if (c2 > n) continue;
        for (int k = 2; k <= r / 2; ++k) {
            long long c = 1;
            for (int t = 0; t < k; ++t) c = c * (r - t) / (t + 1);
            if (c > n) break;
            f[(int)c] += (k == r - k ? 1 : 2);
        }
    }

    map<int, int> hist;
    for (int x = 2; x <= n; ++x) ++hist[f[x]];
    for (const auto &[v, c] : hist) cout << v << " " << c << "\n";
    return 0;
}
