#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

/* 最大独立集 = 补图最大团，贪心着色上界的分支限界。
   m ≤ 100，用位图（每点 2 个 uint64）存补图邻居。 */

typedef unsigned long long ull;

static int m;
static int price_[105];
static ull comp_[105][2];       /* comp[v] = 与 v 可同时选的点集 */

static int bestSize = -1, bestPrice = INT_MAX;
static int curBest[105], curBestN;
static int cur_[105], curN;
static int colBound[128], colOrder[128];

static int colorSort(const ull* P) {
    ull rem[2] = {P[0], P[1]};
    int cnt = 0, color = 0;
    while (rem[0] || rem[1]) {
        ++color;
        ull avail0 = rem[0], avail1 = rem[1];
        while (avail0 || avail1) {
            int v;
            if (avail0) v = __builtin_ctzll(avail0);
            else v = 64 + __builtin_ctzll(avail1);
            if (v < 64) avail0 &= ~(1ULL << v); else avail1 &= ~(1ULL << (v - 64));
            if (v < 64) rem[0] &= ~(1ULL << v); else rem[1] &= ~(1ULL << (v - 64));
            avail0 &= ~comp_[v][0];
            avail1 &= ~comp_[v][1];
            colOrder[cnt] = v;
            colBound[cnt] = color;
            ++cnt;
        }
    }
    return cnt;
}

static void expand(const ull* P, int size, int psum) {
    int cand = __builtin_popcountll(P[0]) + __builtin_popcountll(P[1]);
    if (size + cand < bestSize) return;
    if (size + cand == bestSize && psum >= bestPrice) return;

    ull Q[2] = {P[0], P[1]};
    int n = colorSort(Q);
    for (int i = n - 1; i >= 0; --i) {
        if (size + colBound[i] < bestSize) return;
        if (size + colBound[i] == bestSize && psum >= bestPrice) return;

        int v = colOrder[i];
        ull Q2[2] = {Q[0] & comp_[v][0], Q[1] & comp_[v][1]};
        cur_[curN++] = v;
        if (size + 1 > bestSize || (size + 1 == bestSize && psum + price_[v] < bestPrice)) {
            bestSize = size + 1;
            bestPrice = psum + price_[v];
            memcpy(curBest, cur_, curN * sizeof(int));
            curBestN = curN;
        }
        expand(Q2, size + 1, psum + price_[v]);
        --curN;
        if (v < 64) Q[0] &= ~(1ULL << v); else Q[1] &= ~(1ULL << (v - 64));
    }
}

static int ids[105];

static int cmpInt(const void* a, const void* b) { return *(const int*)a - *(const int*)b; }

int main(void) {
    int nTips;
    if (scanf("%d %d", &nTips, &m) != 2) return 0;
    static int ta[105], tb[105];
    for (int i = 0; i < nTips; ++i) scanf("%d %d", &ta[i], &tb[i]);

    for (int i = 0; i < m; ++i) scanf("%d %d", &ids[i], &price_[i]);

    /* 按 ID 升序重编号 */
    static int ord[105];
    for (int i = 0; i < m; ++i) ord[i] = i;
    for (int x = 1; x < m; ++x) {           /* 插入排序，按 id 升序 */
        int v = ord[x];
        int y = x - 1;
        while (y >= 0 && ids[ord[y]] > ids[v]) { ord[y + 1] = ord[y]; --y; }
        ord[y + 1] = v;
    }
    static int nid[105], npr[105];
    for (int i = 0; i < m; ++i) { nid[i] = ids[ord[i]]; npr[i] = price_[ord[i]]; }
    memcpy(ids, nid, sizeof(int) * m);
    memcpy(price_, npr, sizeof(int) * m);

    static char conflict[105][105];
    memset(conflict, 0, sizeof conflict);
    for (int i = 0; i < nTips; ++i) {
        int a = -1, b = -1;
        for (int k = 0; k < m; ++k) {
            if (ids[k] == ta[i]) a = k;
            if (ids[k] == tb[i]) b = k;
        }
        if (a >= 0 && b >= 0) { conflict[a][b] = conflict[b][a] = 1; }
    }

    memset(comp_, 0, sizeof comp_);
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < m; ++j) {
            if (i == j || conflict[i][j]) continue;
            comp_[i][j >> 6] |= 1ULL << (j & 63);
        }

    ull P[2] = {0, 0};
    for (int i = 0; i < m; ++i) P[i >> 6] |= 1ULL << (i & 63);
    curN = 0; curBestN = 0;
    expand(P, 0, 0);

    static int out[105];
    for (int i = 0; i < curBestN; ++i) out[i] = ids[curBest[i]];
    qsort(out, curBestN, sizeof(int), cmpInt);

    printf("%d\n", curBestN);
    for (int i = 0; i < curBestN; ++i) printf(i ? " %03d" : "%03d", out[i]);
    printf("\n%d\n", bestPrice);
    return 0;
}
