// 蓝桥杯 2025 省赛 C/C++ C 组 · H · 登山
//
// 题意：n×m 高度矩阵，从 (p,q) 可走到同列更高处（在上方时）或更低处（在下方时），
//       行内同理（右侧更低、左侧更高）。对每个格子求可达最高高度，输出平均值（保留 6 位小数）。
// 做法：注意四种走法都是「对称」的：若 u 能到 v，v 也能到 u。所以可达关系是等价关系，
//       每个格子能到的最高高度就是它所在「连通块」的最大高度。
//       行内：位置 j 与 j+1 连通当且仅当切点不干净，即 max(a[0..j]) > min(a[j+1..m-1])；
//       列内同理。用并查集把这类相邻格合并，O(nm α)。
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

    for (int i = 0; i < n; ++i) {                       // 行内
        int base = i * m;
        pre[0] = a[base];
        for (int j = 1; j < m; ++j) pre[j] = max(pre[j - 1], a[base + j]);
        suf[m - 1] = a[base + m - 1];
        for (int j = m - 2; j >= 0; --j) suf[j] = min(suf[j + 1], a[base + j]);
        for (int j = 0; j + 1 < m; ++j)
            if (pre[j] > suf[j + 1]) uni(base + j, base + j + 1);
    }
    for (int j = 0; j < m; ++j) {                       // 列内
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
    long long d = (rem * 2000000LL + total) / (2LL * total);   // round(rem/total * 1e6)
    if (d == 1000000) { ++q; d = 0; }
    printf("%lld.%06lld\n", q, d);
    return 0;
}
