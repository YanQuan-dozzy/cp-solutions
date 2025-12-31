#include <stdio.h>
#include <string.h>

/* 1033: 三角数判定 + 子集和 DP */

#define MOD 1000000007LL

static long long dp[200005];

int main(void) {
    int N, A, B;
    if (scanf("%d %d %d", &N, &A, &B) != 3) return 0;

    int k = 0;
    long long total = 0;
    while (total < N) { ++k; total += k; }
    if (total != N) { printf("0\n"); return 0; }

    memset(dp, 0, sizeof(long long) * (N + 1));
    dp[0] = 1;
    int reach = 0;
    for (int i = 1; i <= k; ++i) {
        for (int s = reach; s >= 0; --s) {
            if (!dp[s]) continue;
            dp[s + i] = (dp[s + i] + dp[s]) % MOD;
        }
        reach += i;
    }

    int lo = (N - B > 0) ? N - B : 0;
    int hi = (A < N) ? A : N;
    long long ans = 0;
    for (int s = lo; s <= hi; ++s) ans = (ans + dp[s]) % MOD;
    printf("%lld\n", ans);
    return 0;
}
