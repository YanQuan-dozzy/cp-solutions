// 蓝桥杯 2026 省赛 研究生组 · J · 间歇性发射
//
// 题意：k 从 2A 到 M，周期编号 V = floor(k/2) - A + 1，V 为奇数时把 k 异或进校验码
//       （初始 S）。给定 A=12345678901235、M=98765432109874、S=20260411，求校验码。
// 做法：k=2t 与 2t+1 的 floor(k/2) 都是 t，V 为奇数 ⇔ t ≡ A (mod 2)。
//       每个完整的 t 贡献 2t ^ (2t+1) = 1；最后一个 t 若 2t+1 > M 就只能异或 2t。
//       数出同奇偶的 t 的个数，按奇偶决定要不要异或 1，再补末尾那一项。
// 复杂度：O(1)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    const ll A = 12345678901235LL;
    const ll M = 98765432109874LL;
    const ll S = 20260411LL;
    const ll T = M / 2;
    ll cntT = 0;
    if (A <= T) {
        // 需要 t ≡ A (mod 2)，而 A 本身与 A 同奇偶，所以起点就是 A
        ll first = A;
        ll last = (T % 2 == A % 2) ? T : T - 1;
        if (first <= last) cntT = (last - first) / 2 + 1;
    }
    bool tailPartial = (2 * T + 1 > M) && (T % 2 == A % 2);
    ll full = cntT - (tailPartial && cntT > 0 ? 1 : 0);
    ll ans = S;
    if (full % 2 == 1) ans ^= 1;
    if (tailPartial && cntT > 0) ans ^= 2 * T;
    printf("%lld\n", ans);   // 98765445405960
    return 0;
}
