#include <stdio.h>
#include <string.h>

/* 相邻两位奇偶相同则取较大的一位，拼成新串 */
static void go(const char *a, char *s)
{
    size_t k = 0;
    for (size_t i = 1; a[i]; ++i) {
        int cur = a[i] - '0', pre = a[i - 1] - '0';
        if ((cur & 1) == (pre & 1))
            s[k++] = a[i] > a[i - 1] ? a[i] : a[i - 1];
    }
    s[k] = '\0';
}

int main(void)
{
    static char a[4096], b[4096], x[4096], y[4096];
    if (!fgets(a, sizeof a, stdin)) return 0;
    if (!fgets(b, sizeof b, stdin)) return 0;

    size_t la = strlen(a);
    while (la > 0 && (a[la - 1] == '\n' || a[la - 1] == '\r')) a[--la] = '\0';
    size_t lb = strlen(b);
    while (lb > 0 && (b[lb - 1] == '\n' || b[lb - 1] == '\r')) b[--lb] = '\0';

    go(a, x);
    go(b, y);

    printf("%s\n", x);
    if (strcmp(x, y) != 0) printf("%s\n", y);
    return 0;
}
