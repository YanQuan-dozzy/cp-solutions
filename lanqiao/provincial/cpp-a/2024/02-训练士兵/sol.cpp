// 蓝桥杯 2024 省赛 C/C++ A 组 B · 训练士兵
//
// 题意：士兵 i 单独训练一次花 p_i 金币，共需 c_i 次；组团训练一次花 S 金币，所有士兵各得 1 次训练。
// 做法：设买了 t 次组团训练，则总花费 f(t) = t*S + Σ_i p_i * max(0, c_i - t)。
//   f(t+1) - f(t) = S - Σ_{c_i > t} p_i，用按 c 分桶的后缀和从 t=0 递增推到 max c，边推边取最小。
// 复杂度：O(n + max c_i)，数值最大约 Σ p_i c_i = 1e17，须开 long long。
#include <bits/stdc++.h>
using namespace std;

static char buf[1 << 20];
static int bpos = 0, blen = 0;
static inline int gc() {
    if (bpos == blen) { blen = (int)fread(buf, 1, sizeof(buf), stdin); bpos = 0; if (blen <= 0) return 0; }
    return buf[bpos++];
}
static inline long long readLL() {
    int c = gc(), neg = 0;
    while (c < '0' || c > '9') { if (!c) return 0; if (c == '-') neg = 1; c = gc(); }
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return neg ? -x : x;
}

int main() {
    int n = (int)readLL();
    long long S = readLL();
    if (!n) return 0;
    vector<long long> p(n);
    vector<int> c(n);
    int maxc = 0;
    long long R = 0;                       // R(0) = Σ p_i * c_i
    for (int i = 0; i < n; ++i) {
        p[i] = readLL();
        c[i] = (int)readLL();
        R += p[i] * c[i];
        maxc = max(maxc, c[i]);
    }
    vector<long long> sp(maxc + 2, 0);     // sp[x] = Σ p_i，其中 c_i == x
    for (int i = 0; i < n; ++i) sp[c[i]] += p[i];

    long long suffix = 0;                  // Σ_{c_i > t} p_i
    for (int x = 1; x <= maxc; ++x) suffix += sp[x];

    long long ans = R;                     // t = 0 时花费即 R(0)
    for (int t = 0; t <= maxc; ++t) {
        ans = min(ans, (long long)t * S + R);
        R -= suffix;                       // R(t+1) = R(t) - Σ_{c_i > t} p_i
        if (t + 1 <= maxc) suffix -= sp[t + 1];
    }
    printf("%lld\n", ans);
    return 0;
}
