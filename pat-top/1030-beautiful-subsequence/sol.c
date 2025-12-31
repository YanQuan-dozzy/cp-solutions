#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 1030: 补集 = 全部非空子序列 - 「相邻差都 > m」的坏子序列（树状数组） */

#define MOD 1000000007LL

static long long tree_[100005];
static int maxv;

static void bitAdd(int i, long long v) {
    for (; i <= maxv; i += i & -i) tree_[i] = (tree_[i] + v) % MOD;
}

static long long bitSum(int i) {
    long long r = 0;
    if (i < 0) return 0;
    for (; i > 0; i -= i & -i) r = (r + tree_[i]) % MOD;
    return r;
}

static long long bitRange(int l, int r) {
    if (l > r) return 0;
    if (l < 1) l = 1;
    if (r > maxv) r = maxv;
    if (l > r) return 0;
    long long res = (bitSum(r) - bitSum(l - 1)) % MOD;
    if (res < 0) res += MOD;
    return res;
}

static long long pw(long long b, long long e) {
    b %= MOD;
    long long r = 1;
    while (e) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

int main(void) {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    static int a[100005];
    maxv = 1;
    for (int i = 0; i < n; ++i) {
        scanf("%d", &a[i]);
        if (a[i] > maxv) maxv = a[i];
    }

    memset(tree_, 0, sizeof(long long) * (maxv + 1));
    long long bad = 0;
    for (int i = 0; i < n; ++i) {
        int x = a[i];
        long long cnt = 1;
        cnt = (cnt + bitRange(1, x - m - 1)) % MOD;
        cnt = (cnt + bitRange(x + m + 1, maxv)) % MOD;
        bitAdd(x, cnt);
        bad = (bad + cnt) % MOD;
    }

    long long all = (pw(2, n) - 1 + MOD) % MOD;
    printf("%lld\n", (all - bad + MOD) % MOD);
    return 0;
}
