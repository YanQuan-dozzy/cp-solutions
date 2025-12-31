#include <stdio.h>

#define MAXC 1005

static char a[MAXC][101];

int main(void) {
    int i, j, n, h, l;
    int ch;
    if (scanf("%d", &n) != 1) return 0;
    getchar();
    h = 0;
    l = 0;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        h += l / n;
        l %= n;
        a[h][l++] = (char)ch;
    }
    for (i = 0; i < n; i++) {
        for (j = h; j >= 0; j--) {
            putchar(a[j][i] ? a[j][i] : ' ');
        }
        putchar('\n');
    }
    return 0;
}
