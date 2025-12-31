#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

/* 1022: 说谎数化成狼人集合的线性函数 + 子集和可行性 DP + 字典序贪心重构。
   bitset<20011> 用两个 uint64（128 位不够，用 314 个 uint64 的数组）。 */

#define OFF 10005
#define BWID (2 * OFF + 1)          /* 20011 */
#define WORDS ((BWID + 63) / 64)    /* 313 */

static int N, M, L;
static int stmt[105];
static int a_[105], b_[105], c_[105];
static int B = 0;

typedef struct { unsigned long long w[WORDS]; } BS;

static BS *g;                       /* g[i*(M+1)+k] */
static BS *gAlloc;

static inline void bsSet(BS* x, int pos) { x->w[pos >> 6] |= 1ULL << (pos & 63); }
static inline int bsTest(const BS* x, int pos) { return (x->w[pos >> 6] >> (pos & 63)) & 1ULL; }

static inline void bsShl(BS* dst, const BS* src, int sh) {
    if (sh == 0) { *dst = *src; return; }
    memset(dst->w, 0, sizeof dst->w);
    for (int i = 0; i < WORDS; ++i) {
        unsigned long long lo = src->w[i] << sh;
        unsigned long long hi = (i + 1 < WORDS) ? (src->w[i + 1] >> (64 - sh)) : 0;
        dst->w[i] = lo | hi;
    }
    /* 最高位溢出丢弃（BWID 范围内本来就不该有） */
}

static inline void bsShr(BS* dst, const BS* src, int sh) {
    if (sh == 0) { *dst = *src; return; }
    memset(dst->w, 0, sizeof dst->w);
    for (int i = WORDS - 1; i >= 0; --i) {
        unsigned long long hi = src->w[i] >> sh;
        unsigned long long lo = (i > 0) ? (src->w[i - 1] << (64 - sh)) : 0;
        dst->w[i] = hi | lo;
    }
}

static int chosen[105], chosenN;

static int okSet(const int* W, int n) {
    static char isWolf[105];
    memset(isWolf, 0, sizeof isWolf);
    for (int i = 0; i < n; ++i) isWolf[W[i]] = 1;
    int liarWolf = 0;
    for (int i = 0; i < n; ++i) {
        int t = abs(stmt[W[i]]);
        int claimWolf = stmt[W[i]] < 0;
        int truth = (isWolf[t] == 1) == (claimWolf == 1);
        if (!truth) ++liarWolf;
    }
    return liarWolf >= 1 && liarWolf <= M - 1;
}

static int found = 0;

static void dfs(int v, int k, int target, int* W, int wN) {
    if (found) return;
    if (k == 0) {
        if (target == 0 && okSet(W, wN)) {
            found = 1;
            memcpy(chosen, W, sizeof(int) * wN);
            chosenN = wN;
        }
        return;
    }
    if (v == 0) return;
    int nt = target - c_[v];
    if (nt + OFF >= 0 && nt + OFF < BWID && bsTest(&g[(v - 1) * (M + 1) + (k - 1)], nt + OFF)) {
        W[wN] = v;
        dfs(v - 1, k - 1, nt, W, wN + 1);
        if (found) return;
    }
    if (target + OFF >= 0 && target + OFF < BWID && bsTest(&g[(v - 1) * (M + 1) + k], target + OFF))
        dfs(v - 1, k, target, W, wN);
}

int main(void) {
    if (scanf("%d %d %d", &N, &M, &L) != 3) return 0;
    for (int i = 1; i <= N; ++i) scanf("%d", &stmt[i]);

    for (int i = 1; i <= N; ++i) {
        int t = abs(stmt[i]);
        if (stmt[i] > 0) ++a_[t];
        else ++b_[t];
    }
    for (int v = 1; v <= N; ++v) {
        c_[v] = a_[v] - b_[v];
        B += b_[v];
    }

    int target = L - B;
    gAlloc = calloc((size_t)(N + 1) * (M + 1), sizeof(BS));
    g = gAlloc;
    bsSet(&g[0 * (M + 1) + 0], OFF);
    for (int i = 1; i <= N; ++i) {
        for (int k = 0; k <= M; ++k) g[i * (M + 1) + k] = g[(i - 1) * (M + 1) + k];
        for (int k = 1; k <= M; ++k) {
            BS tmp;
            if (c_[i] >= 0) {
                bsShl(&tmp, &g[(i - 1) * (M + 1) + (k - 1)], c_[i]);
                for (int w = 0; w < WORDS; ++w) g[i * (M + 1) + k].w[w] |= tmp.w[w];
            } else {
                bsShr(&tmp, &g[(i - 1) * (M + 1) + (k - 1)], -c_[i]);
                for (int w = 0; w < WORDS; ++w) g[i * (M + 1) + k].w[w] |= tmp.w[w];
            }
        }
    }

    if (target + OFF < 0 || target + OFF >= BWID ||
        !bsTest(&g[N * (M + 1) + M], target + OFF)) {
        printf("No Solution\n");
        return 0;
    }
    static int W[105];
    dfs(N, M, target, W, 0);
    if (!found) { printf("No Solution\n"); return 0; }

    for (int i = 0; i < chosenN; ++i)
        printf(i ? " %d" : "%d", chosen[i]);
    printf("\n");
    return 0;
}
