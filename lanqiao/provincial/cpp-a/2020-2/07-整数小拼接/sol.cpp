// 蓝桥杯 2020 省赛第二场 C/C++ A 组 G · 整数小拼接
//
// 题意：从 n 个数中选两个下标不同的数，前后拼成一个整数（顺序不同算两种），
//       统计拼出的整数 <= K 的拼法数。
// 做法：A_i 在前时，拼接值 = A_i * 10^{len(A_j)} + A_j。把 A 按位数分组排序，
//       枚举 A_i 和 len(A_j)，用 upper_bound 统计 A_j <= K - A_i*10^{len} 的个数，
//       A_j 位数与 A_i 相同时要减掉 i 自己（i != j）。
// 复杂度：O(n log n + 10 n log n)，n <= 1e5，答案最大约 n^2 需 long long。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static int digits(ll v) {
    int c = 0;
    while (v) {
        ++c;
        v /= 10;
    }
    return c ? c : 1;  // 题目 Ai >= 1
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    ll K;
    if (!(cin >> n >> K)) return 0;
    vector<ll> a(n);
    vector<vector<ll>> bucket(11);  // bucket[位数]
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        bucket[digits(a[i])].push_back(a[i]);
    }
    for (int L = 1; L <= 10; ++L) sort(bucket[L].begin(), bucket[L].end());

    ll pw10[11];
    pw10[0] = 1;
    for (int i = 1; i <= 10; ++i) pw10[i] = pw10[i - 1] * 10;

    ll ans = 0;
    for (int i = 0; i < n; ++i) {
        ll v = a[i];
        int lv = digits(v);
        for (int L = 1; L <= 10; ++L) {
            if (v > K / pw10[L]) break;  // v*10^L > K，更长的 L 只会更糟
            ll rest = K - v * pw10[L];   // A_j 允许的最大值
            const vector<ll> &b = bucket[L];
            ll cnt = upper_bound(b.begin(), b.end(), rest) - b.begin();
            if (lv == L && v <= rest) --cnt;  // 去掉 i == j 的那种「拼自己」
            ans += cnt;
        }
    }
    cout << ans << '\n';
    return 0;
}
