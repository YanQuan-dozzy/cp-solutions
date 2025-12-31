// 蓝桥杯 2022 省赛 C/C++ B 组 · C · 刷题统计
//
// 题意：周一到周五每天做 a 题，周六周日每天做 b 题，问第几天做题总数 >= n（从周一起算）。
// 做法：一周共 week = 5a+2b 题，先整周跳过，余量再逐天减，天数超过 n 即停。
// 复杂度：O(1)（逐天最多 7 轮）。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ll a, b, n;
    if (scanf("%lld %lld %lld", &a, &b, &n) != 3) return 0;
    ll week = 5 * a + 2 * b;      // 一周的总题量
    ll full = n / week;           // 完整周数
    ll ans = full * 7;
    ll rem = n - full * week;     // 余下还需的题数
    for (int d = 0; d < 7 && rem > 0; ++d) {
        ++ans;
        rem -= (d < 5 ? a : b);
    }
    printf("%lld\n", ans);
    return 0;
}
