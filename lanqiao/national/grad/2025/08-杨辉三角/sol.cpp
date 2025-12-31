// 蓝桥杯 2025 国赛 研究生组 · H · 杨辉三角
// 题意：f(x) 为 x 在杨辉三角中出现的次数；对 2<=x<=n 按 f(x) 分组，输出每组个数（按 f 升序）。
// 做法：边界组合数 C(r,1)=C(r,r-1)=r，故 x>=3 天然出现 2 次，2 只出现 1 次；
//       再枚举内部组合数 C(r,k)（2<=k<=r/2），非中心位置贡献 2 次、中心位置贡献 1 次。
// 复杂度：枚举的内部组合数有限，O(n log n) 量级。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> f(n + 1, 0);
    for (int x = 3; x <= n; ++x) f[x] = 2;
    if (n >= 2) f[2] = 1;

    for (int r = 2; ; ++r) {
        long long c = 1;
        bool overflow = false;
        for (int k = 2; k <= r / 2; ++k) {
            c = c * (r - k + 1) / k;
            if (c > n) { overflow = true; break; }
            if (k == r - k) f[(int)c] += 1;
            else f[(int)c] += 2;
        }
        // C(r,2) 已超过 n 时，更大的 r 内部组合数只会更大，可停止
        if ((long long)r * (r - 1) / 2 > n) break;
        (void)overflow;
    }

    map<int, int> groups;  // f 值 -> 数字个数
    for (int x = 2; x <= n; ++x) groups[f[x]]++;
    for (auto [v, cnt] : groups) cout << v << " " << cnt << "\n";
    return 0;
}
