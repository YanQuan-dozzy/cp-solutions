// 蓝桥杯 2024 省赛 C/C++ A 组 E · 因数计数
//
// 题意：统计有序四元组 (i,j,k,l)（四个下标互不相同）的数量，满足 a_i | a_k 且 a_j | a_l。
// 做法：先把「两个约束各自独立」的计数 E^2 求出，再用「下标必须互不相同」的集合划分容斥
//   （Möbius 公式：Σ_π Π_block (-1)^{|B|-1}(|B|-1)! F(π)），15 种划分合并后只剩 6 个量：
//   E = Σ cnt[v]·D[v]，C2 = Σ cnt[v]·D[v]·W[v]，H1 = Σ cnt[v]·W[v]²，H2 = Σ cnt[v]·D[v]²，
//   Q = Σ cnt[v]²，以及 n。其中 D[v] 是值为 v 的因数的下标个数，W[v] 是值为 v 的倍数的下标个数。
//   答案 = E² - 2nE + 9E - H1 - 2C2 - H2 + n² + Q - 6n。
// 复杂度：O(maxA log maxA)，答案量级 n^4 = 1e20，需 __int128。
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef __int128 lll;

static void print128(lll x) {
    if (x == 0) { puts("0"); return; }
    string s;
    while (x > 0) { s.push_back('0' + (int)(x % 10)); x /= 10; }
    reverse(s.begin(), s.end());
    puts(s.c_str());
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    const int MAXA = 100005;
    static int cnt[MAXA];
    int maxa = 0;
    for (int i = 0; i < n; ++i) {
        int x;
        scanf("%d", &x);
        ++cnt[x];
        maxa = max(maxa, x);
    }

    static ll D[MAXA], W[MAXA];             // D[v]: 值整除 v 的下标数；W[v]: 值是 v 的倍数的下标数
    for (int v = 1; v <= maxa; ++v) {
        if (!cnt[v]) continue;
        for (int m = v; m <= maxa; m += v) D[m] += cnt[v];
    }
    for (int v = 1; v <= maxa; ++v)
        for (int m = v; m <= maxa; m += v) W[v] += cnt[m];

    ll E = 0, C2 = 0, H1 = 0, H2 = 0, Q = 0;
    for (int v = 1; v <= maxa; ++v) {
        if (!cnt[v]) continue;
        ll c = cnt[v];
        E += c * D[v];
        C2 += c * D[v] * W[v];
        H1 += c * W[v] * W[v];
        H2 += c * D[v] * D[v];
        Q += c * c;
    }

    lll ans = (lll)E * E
            - (lll)2 * n * E + (lll)9 * E
            - (lll)H1 - (lll)2 * C2 - (lll)H2
            + (lll)n * n + (lll)Q - (lll)6 * n;
    print128(ans);
    return 0;
}
