#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAXLEN 1000005

static char s[MAXLEN];

int main(void) {
    if (fgets(s, sizeof s, stdin) == NULL) return 0;
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) s[--len] = '\0';
    int n = (int)len;

    /* f[i][j] 只依赖 f[i-1][*] 和"上一个同字符位置 q 的 f[q][*]"，因此只需 O(1) 状态 */
    long long f[4] = {1, 0, 0, 0};
    int lastpos[26];
    long long lastrow[26][4];
    for (int c = 0; c < 26; ++c) {
        lastpos[c] = -1;
        lastrow[c][0] = lastrow[c][1] = lastrow[c][2] = lastrow[c][3] = 0;
    }

    for (int i = 1; i <= n; ++i) {
        int c = s[i - 1] - 'a';
        long long prev[4] = {f[0], f[1], f[2], f[3]};
        long long nf[4];
        int q = lastpos[c];
        for (int j = 0; j < 4; ++j) {
            if (j > i) { nf[j] = 0; continue; }
            long long val = 0;
            if (j >= 1) val += prev[j - 1];
            val += prev[j];
            if (q >= 0) {
                int k = q - i + j + 1;
                if (k >= 0 && k <= 3) val -= lastrow[c][k];
            }
            nf[j] = val;
        }
        for (int j = 0; j < 4; ++j) f[j] = nf[j];
        lastpos[c] = i - 1;
        for (int j = 0; j < 4; ++j) lastrow[c][j] = prev[j];
    }

    long long ans = 0;
    for (int j = 0; j < 4 && j <= n; ++j) ans += f[j];
    printf("%lld\n", ans);
    return 0;
}
