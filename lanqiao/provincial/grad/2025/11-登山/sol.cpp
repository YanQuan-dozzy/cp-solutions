// 蓝桥杯 2025 省赛 研究生组 · K · 登山
//
// 题意：n×m 高度矩阵，四种走法：同列下坡/上坡、同行右低/左高，求每个格子可达的最高高度的
//       平均值（保留 6 位小数）。（与 2025 省赛 C 组 H 题同题）
// 做法：四种走法互为逆 => 可达关系是等价关系，答案是所在连通块的最大值。
//       行内 j 与 j+1 连通 ⇔ max(a[0..j]) > min(a[j+1..m-1])，列内同理，并查集合并。
// 复杂度：O(nm α)
#include <bits/stdc++.h>
using namespace std;

static vector<int> par;

static int find(int x) {
    while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; }
    return x;
}
static void uni(int a, int b) {
    a = find(a); b = find(b);
    if (a != b) par[a] = b;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    int total = n * m;
    vector<int> a(total);
    for (int i = 0; i < total; ++i) scanf("%d", &a[i]);

    par.resize(total);
    for (int i = 0; i < total; ++i) par[i] = i;

    int L = max(n, m);
    vector<int> pre(L), suf(L);

    for (int i = 0; i < n; ++i) {
        int base = i * m;
        pre[0] = a[base];
        for (int j = 1; j < m; ++j) pre[j] = max(pre[j - 1], a[base + j]);
        suf[m - 1] = a[base + m - 1];
        for (int j = m - 2; j >= 0; --j) suf[j] = min(suf[j + 1], a[base + j]);
        for (int j = 0; j + 1 < m; ++j)
            if (pre[j] > suf[j + 1]) uni(base + j, base + j + 1);
    }
    for (int j = 0; j < m; ++j) {
        pre[0] = a[j];
        for (int i = 1; i < n; ++i) pre[i] = max(pre[i - 1], a[i * m + j]);
        suf[n - 1] = a[(n - 1) * m + j];
        for (int i = n - 2; i >= 0; --i) suf[i] = min(suf[i + 1], a[i * m + j]);
        for (int i = 0; i + 1 < n; ++i)
            if (pre[i] > suf[i + 1]) uni(i * m + j, (i + 1) * m + j);
    }

    vector<int> compMax(total, 0);
    for (int i = 0; i < total; ++i) {
        int r = find(i);
        compMax[r] = max(compMax[r], a[i]);
    }
    long long sum = 0;
    for (int i = 0; i < total; ++i) sum += compMax[find(i)];

    long long q = sum / total, rem = sum % total;
    long long d = (rem * 2000000LL + total) / (2LL * total);
    if (d == 1000000) { ++q; d = 0; }
    printf("%lld.%06lld\n", q, d);
    return 0;
}
