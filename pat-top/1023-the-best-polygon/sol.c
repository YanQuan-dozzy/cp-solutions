#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <limits.h>

/* 1023: 点集按极角排序 + 扇形三角剖分区间 DP 求最大面积 n 边形 */

#define MAXN 305

static long long X[MAXN], Y[MAXN];
static int order[MAXN];
static long long px[MAXN], py[MAXN];
static int N, n;

static int cmpIdx(const void* a, const void* b);

static double ang[MAXN];

static int cmpIdx(const void* a, const void* b) {
    int i = *(const int*)a, j = *(const int*)b;
    if (ang[i] < ang[j]) return -1;
    if (ang[i] > ang[j]) return 1;
    return 0;
}

static long long dp[MAXN][12];
static int pre[MAXN][12];

static long long crossAt(int a, int b, int c) {
    return (px[b] - px[a]) * (py[c] - py[a]) - (py[b] - py[a]) * (px[c] - px[a]);
}

int main(void) {
    if (scanf("%d %d", &N, &n) != 2) return 0;
    for (int i = 0; i < N; ++i) {
        char a[64], b[64];
        scanf("%s %s", a, b);
        X[i] = llround(strtold(a, NULL) * 1000000.0L);
        Y[i] = llround(strtold(b, NULL) * 1000000.0L);
    }

    long double cx = 0, cy = 0;
    for (int i = 0; i < N; ++i) { cx += X[i]; cy += Y[i]; }
    cx /= N; cy /= N;
    for (int i = 0; i < N; ++i)
        ang[i] = atan2((double)((long double)Y[i] - cy), (double)((long double)X[i] - cx));
    for (int i = 0; i < N; ++i) order[i] = i;
    qsort(order, N, sizeof(int), cmpIdx);
    for (int i = 0; i < N; ++i) { px[i] = X[order[i]]; py[i] = Y[order[i]]; }

    long long best = LLONG_MIN;
    static int bestPoly[12];
    int bestPolyN = 0;

    static int poly[12];
    for (int a = 0; a < N; ++a) {
        for (int i = 0; i < N; ++i)
            for (int k = 0; k <= n; ++k) { dp[i][k] = LLONG_MIN; pre[i][k] = -1; }
        for (int i = a + 1; i < N; ++i) dp[i][2] = 0;
        for (int k = 3; k <= n; ++k)
            for (int i = a + k - 1; i < N; ++i) {
                long long bv = LLONG_MIN;
                int bj = -1;
                for (int j = a + k - 2; j < i; ++j) {
                    if (dp[j][k - 1] == LLONG_MIN) continue;
                    long long cand = dp[j][k - 1] + crossAt(a, j, i);
                    if (cand > bv) { bv = cand; bj = j; }
                }
                dp[i][k] = bv;
                pre[i][k] = bj;
            }
        for (int i = a + n - 1; i < N; ++i) {
            if (dp[i][n] == LLONG_MIN) continue;
            long long area = dp[i][n];
            if (area < 0) area = -area;
            if (area > best) {
                best = area;
                int pn = 0;
                int cur = i, k = n;
                while (cur != -1 && k >= 2) { poly[pn++] = cur; cur = pre[cur][k]; --k; }
                poly[pn++] = a;
                memcpy(bestPoly, poly, sizeof(int) * pn);
                bestPolyN = pn;
            }
        }
    }

    /* 转回原始下标并降序输出 */
    static int out[12];
    for (int i = 0; i < bestPolyN; ++i) out[i] = order[bestPoly[i]];
    for (int x = 1; x < bestPolyN; ++x) {      /* 降序插入排序 */
        int v = out[x];
        int y = x - 1;
        while (y >= 0 && out[y] < v) { out[y + 1] = out[y]; --y; }
        out[y + 1] = v;
    }
    for (int i = 0; i < bestPolyN; ++i)
        printf(i ? " %d" : "%d", out[i]);
    printf("\n");
    return 0;
}
