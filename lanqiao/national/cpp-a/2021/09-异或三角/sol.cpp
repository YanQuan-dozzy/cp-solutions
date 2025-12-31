// 蓝桥杯 2021 国赛 C/C++ A 组 · I · 异或三角
// 题意：对每个 n，统计 1≤a,b,c≤n、a xor b xor c=0 且能构成三角形的有序三元组个数。
// 做法：固定 a 为最大值、枚举 b≤a，c=a xor b。数位 DP 记录 a 是否贴 n、b 是否贴 a、
// 是否已满足 c<a（a,b 共有 1 位）、是否已满足 b+c>a（b 有 a 没有的 1 位）。
// 每个三元组按最大元归属 3 种排列，结果乘 3；复杂度 O(T·log n·状态数)。
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

ll n;
ll dp[32][2][2][2][2];
int num[32];

ll dfs(int len, bool lim1, bool lim2, bool ok1, bool ok2) {
    if (!len) return ok2 ? 1 : 0;
    ll &mem = dp[len][lim1][lim2][ok1][ok2];
    if (~mem) return mem;
    int up1 = lim1 ? num[len] : 1;
    ll res = 0;
    for (int i = 0; i <= up1; ++i) {
        int up2 = lim2 ? i : 1;
        for (int j = 0; j <= up2; ++j) {
            if (!ok1 && !i && j) continue;  // a 尚未领先 b 时，不允许 b 该位为 1
            res += dfs(len - 1,
                       lim1 && i == up1,
                       lim2 && j == up2,
                       ok1 || (j == 1 && i == 1),
                       ok2 || (j == 1 && j != i));
        }
    }
    return mem = res;
}

ll solve(ll x) {
    memset(dp, -1, sizeof(dp));
    int len = 0;
    while (x) { num[++len] = x & 1; x >>= 1; }
    return dfs(len, true, true, false, false);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        cin >> n;
        cout << solve(n) * 3 << "\n";
    }
    return 0;
}
