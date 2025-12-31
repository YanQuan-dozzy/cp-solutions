// 蓝桥杯 2024 省赛 研究生组 · B · 召唤数学精灵
//
// 题意：统计 1..2024041331404202 中有多少个 i 使 100 | A(i) - B(i)，
//       A(i)=i(i+1)/2，B(i)=i!。
// 做法：i>=10 时 i! 已含 2 与 5 各两次以上，100 | i!，故只需 A(i)=i(i+1)/2 ≡ 0 (mod 100)，
//       即 i(i+1) ≡ 0 (mod 200)。gcd(i,i+1)=1 => 8 与 25 必须分别落在 i、i+1 之一：
//       剩余类 i ≡ 0、24、175、199 (mod 200)，每个周期 4 个。
//       i=1..9 暴力：i=1（0）、i=3（0）满足，共 2 个。
// 复杂度：O(1)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    const ll N = 2024041331404202LL;   // 远小于 9.2e18
    static const int res[4] = {0, 24, 175, 199};
    ll ans = 2;                        // i = 1、3
    for (int r : res) {
        ans += (r == 0) ? (N / 200) : ((N - r) / 200 + 1);
    }
    printf("%lld\n", ans);             // 40480826628086
    return 0;
}
