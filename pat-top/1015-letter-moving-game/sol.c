#include <stdio.h>
#include <string.h>

/* 1015: 最少移动次数 = |S| - (T 的连续子串中最长的、同时是 S 子序列的长度) */

static char s[1005], t[1005];

int main(void) {
    if (scanf("%s %s", s, t) != 2) return 0;
    int n = (int)strlen(s);
    int tl = (int)strlen(t);

    int best = 0;
    for (int start = 0; start < tl; ++start) {
        int pos = 0, len = 0;
        for (int i = start; i < tl; ++i) {
            while (pos < n && s[pos] != t[i]) ++pos;
            if (pos == n) break;
            ++pos;
            ++len;
        }
        if (len > best) best = len;
    }
    printf("%d\n", n - best);
    return 0;
}
