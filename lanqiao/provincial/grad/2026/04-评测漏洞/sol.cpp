// 蓝桥杯 2026 省赛 研究生组 · D · 评测漏洞
//
// 题意：统计 i<j 且 (a_i + a_j)^2 = a_i + a_j 的对数。
// 做法：令 s = a_i + a_j，s^2 = s ⇔ s ∈ {0, 1}。扫一遍，用哈希表统计「前面出现过多少次
//       -a_j」与「多少次 1-a_j」。
// 复杂度：O(n)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    unordered_map<ll, int> cnt;
    cnt.reserve(n * 2);
    ll ans = 0;
    for (int i = 0; i < n; ++i) {
        ll x;
        scanf("%lld", &x);
        auto it1 = cnt.find(-x);            // 和为 0
        if (it1 != cnt.end()) ans += it1->second;
        auto it2 = cnt.find(1 - x);         // 和为 1
        if (it2 != cnt.end()) ans += it2->second;
        ++cnt[x];
    }
    printf("%lld\n", ans);
    return 0;
}
