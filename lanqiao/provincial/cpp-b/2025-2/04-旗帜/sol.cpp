// 蓝桥杯 2025 省赛 第二场 C/C++ B 组 · D · 旗帜
//
// 题意：h 行 w 列的图形，第 r 行（r 从 0 开始）从 LANQIAO 的第 r 个字符开始循环填，
//       求图形中字母 A 的个数。
// 做法：LANQIAO 周期为 7，A 出现在第 1、5 个位置。第 r 行的第 c 列字符下标为 (c + r) mod 7，
//       所以 A 的位置满足 c ≡ 1-r 或 5-r (mod 7)。逐行计数即可，行模式以 7 为周期循环。
// 复杂度：O(1)。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// 第 r 行（0 起）中 A 的个数：c 满足 (c + r) % 7 == 1 或 == 5
ll rowA(ll r, ll w) {
    ll res = 0;
    for (int target : {1, 5}) {
        ll t = ((target - r) % 7 + 7) % 7;      // 首个满足条件列的下标
        if (t < w) res += (w - t + 6) / 7;      // t, t+7, t+14, ... 落在 [0, w)
    }
    return res;
}

int main() {
    ll h, w;
    if (scanf("%lld %lld", &h, &w) != 2) return 0;
    ll cycle = 0;                                // 连续 7 行的 A 数
    for (int r = 0; r < 7; ++r) cycle += rowA(r, w);
    ll ans = (h / 7) * cycle;
    for (ll r = 0; r < h % 7; ++r) ans += rowA(r, w);
    printf("%lld\n", ans);
    return 0;
}
