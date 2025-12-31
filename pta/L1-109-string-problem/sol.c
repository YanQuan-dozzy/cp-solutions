#include <stdio.h>
#include <string.h>

static char S[100005];
static long long w[26];
static long long cnt[26];

int main(void) {
    if (scanf("%100004s", S) != 1) return 0;
    for (int i = 0; i < 26; ++i) scanf("%lld", &w[i]);
    for (char *p = S; *p; ++p) ++cnt[*p - 'a'];
    long long score = 0;
    for (int i = 0; i < 26; ++i) score += cnt[i] * w[i];
    for (int i = 0; i < 26; ++i) {
        if (i) putchar(' ');
        printf("%lld", cnt[i]);
    }
    printf("\n%lld\n", score);
    return 0;
}
