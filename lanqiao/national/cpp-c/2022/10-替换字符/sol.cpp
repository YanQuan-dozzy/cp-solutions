// 蓝桥杯 2022 国赛 C/C++ C 组 · J · 替换字符
// 题意：m 次操作，把区间 [l,r] 内所有字母 x 改成 y，求最终字符串。
// 做法：分块 + 并查集。每个块记录每种颜色第一次出现的位置 id[b][c]，
//       块内位置通过并查集指向同色代表元；散块下放颜色后暴力重构并查集，
//       整块按“有 x 无 y / 有 y 无 x / 两者都有”三种情况合并颜色。
// 复杂度：均摊 O((n+m)·√n)，暴力逐点替换为 O(nm) 会超时。
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100010;
int n, len, blo;
int L[MAXN], R[MAXN], pos[MAXN];
int fa[MAXN], a[MAXN], col[MAXN];
int id[MAXN][27];

int find(int x) {
    return fa[x] == x ? x : fa[x] = find(fa[x]);
}

// 重构第 now 个块：先把代表元颜色落到每个位置，再在 [l,r] 内执行 x→y，最后重建并查集
void resetBlock(int l, int r, int x, int y) {
    int now = pos[l];
    for (int i = L[now]; i <= R[now]; ++i) {
        a[i] = col[find(i)];
        id[now][a[i]] = 0;
    }
    for (int i = l; i <= r; ++i)
        if (a[i] == x) a[i] = y;
    for (int i = L[now]; i <= R[now]; ++i) {
        if (!id[now][a[i]]) {
            id[now][a[i]] = i;
            col[i] = a[i];
        }
        fa[i] = id[now][a[i]];
    }
}

// 整块把颜色 x 合并到颜色 y
void mergeBlock(int b, int x, int y) {
    if (!id[b][x]) return;
    if (!id[b][y]) {
        id[b][y] = id[b][x];
        id[b][x] = 0;
        col[id[b][y]] = y;
        return;
    }
    fa[id[b][x]] = id[b][y];
    id[b][x] = 0;
}

void solveOp(int l, int r, int x, int y) {
    if (x == y) return;
    int lp = pos[l], rp = pos[r];
    if (lp == rp) {
        bool has = false;
        for (int i = L[lp]; i <= R[lp]; ++i)
            if (col[find(i)] == x) { has = true; break; }
        if (has) resetBlock(l, r, x, y);
        return;
    }
    bool has = false;
    for (int i = l; i <= R[lp]; ++i)
        if (col[find(i)] == x) { has = true; break; }
    if (has) resetBlock(l, R[lp], x, y);

    has = false;
    for (int i = L[rp]; i <= r; ++i)
        if (col[find(i)] == x) { has = true; break; }
    if (has) resetBlock(L[rp], r, x, y);

    for (int b = lp + 1; b <= rp - 1; ++b) mergeBlock(b, x, y);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    len = (int)s.size();
    blo = max(1, (int)sqrt(len));

    int blocks = (len + blo - 1) / blo;
    for (int b = 1; b <= blocks; ++b) {
        L[b] = (b - 1) * blo + 1;
        R[b] = min(b * blo, len);
        for (int i = L[b]; i <= R[b]; ++i) pos[i] = b;
    }
    for (int i = 1; i <= len; ++i) {
        a[i] = s[i - 1] - 'a' + 1;
        if (!id[pos[i]][a[i]]) {
            id[pos[i]][a[i]] = i;
            col[i] = a[i];
        }
        fa[i] = id[pos[i]][a[i]];
    }

    cin >> n;
    for (int i = 0; i < n; ++i) {
        int l, r;
        char x, y;
        cin >> l >> r >> x >> y;
        solveOp(l, r, x - 'a' + 1, y - 'a' + 1);
    }

    for (int i = 1; i <= len; ++i)
        cout << (char)(col[find(i)] + 'a' - 1);
    cout << '\n';
    return 0;
}
