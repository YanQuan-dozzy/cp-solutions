#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

/* 1017: 树状数组求 LIS / LDS，再按长度与对称性取最优峰 */

#define MAXN 10005

static int a[MAXN];
static int tree_[MAXN];
static int sorted_[MAXN];
static int m;

static void bitUpdate(int i, int v) {
    for (; i <= m; i += i & -i)
        if (tree_[i] < v) tree_[i] = v;
}

static int bitQuery(int i) {
    int r = 0;
    for (; i > 0; i -= i & -i)
        if (tree_[i] > r) r = tree_[i];
    return r;
}

static int rankOf(int x) {
    int lo = 0, hi = m - 1;
    while (lo < hi) {
        int mid = (lo + hi) >> 1;
        if (sorted_[mid] < x) lo = mid + 1;
        else hi = mid;
    }
    return lo + 1;
}

static int cmpInt(const void* a, const void* b) {
    return *(const int*)a - *(const int*)b;
}

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) scanf("%d", &a[i]);

    for (int i = 0; i < n; ++i) sorted_[i] = a[i];
    qsort(sorted_, n, sizeof(int), cmpInt);
    /* 去重 */
    m = 0;
    for (int i = 0; i < n; ++i)
        if (i == 0 || sorted_[i] != sorted_[i - 1]) sorted_[m++] = sorted_[i];

    static int up[MAXN], down[MAXN];
    memset(tree_, 0, sizeof(int) * (m + 1));
    for (int i = 0; i < n; ++i) {
        int r = rankOf(a[i]);
        up[i] = bitQuery(r - 1) + 1;
        bitUpdate(r, up[i]);
    }
    memset(tree_, 0, sizeof(int) * (m + 1));
    for (int i = n - 1; i >= 0; --i) {
        int r = rankOf(a[i]);
        down[i] = bitQuery(r - 1) + 1;
        bitUpdate(r, down[i]);
    }

    int bestLen = 0, bestDiff = INT_MAX, bestIdx = -1;
    for (int i = 0; i < n; ++i) {
        if (up[i] < 2 || down[i] < 2) continue;
        int len = up[i] + down[i] - 1;
        int diff = up[i] - down[i];
        if (diff < 0) diff = -diff;
        if (len > bestLen || (len == bestLen && diff < bestDiff)) {
            bestLen = len; bestDiff = diff; bestIdx = i;
        }
    }

    if (bestIdx < 0) { printf("No peak shape\n"); return 0; }
    printf("%d %d %d\n", bestLen, bestIdx + 1, a[bestIdx]);
    return 0;
}
