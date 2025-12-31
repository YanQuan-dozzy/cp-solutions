#include <stdio.h>
#include <stdlib.h>

/* 1029: 段出现次数 = 组合数（指数模 MOD-1），乘幂求积 */

#define MOD 1000000007LL
#define PHI (MOD - 1)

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

static int C[1005][1005];

int main(void) {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    static long long pre[1005];
    pre[0] = 0;
    for (int i = 0; i < n; ++i) {
        long long x;
        scanf("%lld", &x);
        pre[i + 1] = pre[i] + x;
    }

    int MX = n + 2;
    for (int i = 0; i <= MX; ++i) {
        C[i][0] = 1;
        for (int j = 1; j <= i; ++j)
            C[i][j] = (int)(((long long)C[i - 1][j - 1] + C[i - 1][j]) % PHI);
    }

    long long ans = 1;
    for (int i = 0; i < n; ++i)
        for (int j = i; j < n; ++j) {
            long long e;
            if (i == 0 && j == n - 1) e = (m == 1) ? 1 : 0;
            else if (i == 0)          e = (n - 2 - j >= 0 && m - 2 >= 0 && m - 2 <= n - 2 - j) ? C[n - 2 - j][m - 2] : 0;
            else if (j == n - 1)      e = (i - 1 >= 0 && m - 2 >= 0 && m - 2 <= i - 1) ? C[i - 1][m - 2] : 0;
            else                      e = (i + n - j - 3 >= 0 && m - 3 >= 0 && m - 3 <= i + n - j - 3) ? C[i + n - j - 3][m - 3] : 0;

            if (e == 0) continue;
            long long s = (pre[j + 1] - pre[i]) % MOD;
            if (s < 0) s += MOD;
            if (s == 0) { printf("0\n"); return 0; }
            ans = ans * pw(s, e) % MOD;
        }
    printf("%lld\n", ans);
    return 0;
}
