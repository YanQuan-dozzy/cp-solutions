#include <stdio.h>
#include <string.h>

static char s[1100];

int main(void) {
    if (!fgets(s, sizeof s, stdin)) return 0;
    size_t k = strlen(s);
    /* 去掉行尾换行（gets 等价行为：不把 '\n' 留在串里） */
    while (k > 0 && (s[k - 1] == '\n' || s[k - 1] == '\r')) s[--k] = '\0';

    int cnt = 0;
    for (size_t i = 0; i <= k; i++) {
        if (i < k && s[i] == '6') {
            cnt++;
        } else {
            if (cnt > 9) printf("27");
            else if (cnt > 3) printf("9");
            else while (cnt-- > 0) printf("6");
            cnt = 0;
            if (i == k) continue;
            putchar(s[i]);
        }
    }
    return 0;
}
