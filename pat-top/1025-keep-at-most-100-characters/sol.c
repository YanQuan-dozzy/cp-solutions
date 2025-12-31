#include <stdio.h>
#include <string.h>

/* 1025: 按长度的不同子序列 DP，长度上限 100 */

#define MOD 1000000007LL
#define LIM 100

static char s[1005];
static long long dp[LIM + 1];
static long long last[26][LIM + 1];

int main(void) {
    if (scanf("%s", s) != 1) return 0;
    memset(dp, 0, sizeof dp);
    memset(last, 0, sizeof last);
    dp[0] = 1;

    for (int i = 0; s[i]; ++i) {
        int c = s[i] - 'a';
        static long long ndp[LIM + 1];
        memcpy(ndp, dp, sizeof dp);
        for (int k = 1; k <= LIM; ++k) {
            long long v = dp[k] + dp[k - 1] - last[c][k - 1];
            v %= MOD;
            if (v < 0) v += MOD;
            ndp[k] = v;
        }
        for (int k = 0; k <= LIM; ++k) last[c][k] = dp[k];
        memcpy(dp, ndp, sizeof dp);
    }

    long long ans = 0;
    for (int k = 1; k <= LIM; ++k) ans = (ans + dp[k]) % MOD;
    printf("%lld\n", ans % MOD);
    return 0;
}
