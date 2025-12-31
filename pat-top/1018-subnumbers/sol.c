#include <stdio.h>
#include <string.h>

/* 1018: 按位贡献。G[i] = 1 + 10 + ... + 10^(n-1-i)（模 1e9+7） */

#define MOD 1000000007LL

static char s[100005];

int main(void) {
    if (scanf("%s", s) != 1) return 0;
    int n = (int)strlen(s);

    static long long G[100005];
    G[n - 1] = 1;
    for (int i = n - 2; i >= 0; --i)
        G[i] = (1 + 10 * G[i + 1]) % MOD;

    long long ans = 0, cnt = 0;
    for (int i = 0; i < n; ++i) {
        if (s[i] != '0') ++cnt;
        ans = (ans + (s[i] - '0') * cnt % MOD * G[i]) % MOD;
    }
    printf("%lld\n", ans % MOD);
    return 0;
}
