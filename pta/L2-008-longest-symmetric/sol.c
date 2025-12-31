/* L2-008 最长对称子串：中心扩展 */
#include <stdio.h>
#include <string.h>

static char s[1005];

int main(void) {
    if (!fgets(s, sizeof(s), stdin)) return 0;
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r')) s[--n] = '\0';

    int ans = 0;
    for (int c = 0; c < (int)n; ++c) {
        int l = c, r = c;
        while (l >= 0 && r < (int)n && s[l] == s[r]) {
            if (r - l + 1 > ans) ans = r - l + 1;
            --l;
            ++r;
        }
        l = c;
        r = c + 1;
        while (l >= 0 && r < (int)n && s[l] == s[r]) {
            if (r - l + 1 > ans) ans = r - l + 1;
            --l;
            ++r;
        }
    }
    printf("%d\n", ans);
    return 0;
}
