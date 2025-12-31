#include <stdio.h>
#include <string.h>

/* E0/E1/E2: 前缀删 0/1/2 个字符得到的不同串数 */

#define MOD 1000000007LL

static char s[1000005];
static long long E0[1000005], E1[1000005], E2[1000005];

int main(void) {
    if (scanf("%s", s) != 1) return 0;
    int n = (int)strlen(s);

    int last[26];
    memset(last, 0, sizeof last);
    E0[0] = 1;

    for (int i = 1; i <= n; ++i) {
        int c = s[i - 1] - 'a';
        E0[i] = 1;
        long long v1 = E1[i - 1] + E0[i - 1];
        if (last[c] && last[c] == i - 1) v1 -= 1;
        E1[i] = v1;
        if (i >= 2) {
            long long v2 = E2[i - 1] + E1[i - 1];
            if (last[c]) {
                int p = last[c], k = p - i + 2;
                if (k == 0) v2 -= E0[p - 1];
                else if (k == 1) v2 -= E1[p - 1];
                else if (k == 2) v2 -= E2[p - 1];
            }
            E2[i] = v2;
        }
        last[c] = i;
    }

    printf("%lld\n", 1 + E1[n] + E2[n]);
    return 0;
}
