#include <stdio.h>

static int cnt_kind(int y) {
    int num[10] = {0};
    int a = y / 1000;
    int b = y / 100 % 10;
    int c = y / 10 % 10;
    int d = y % 10;
    num[a]++;
    num[b]++;
    num[c]++;
    num[d]++;
    if (num[a] == 4 || num[b] == 4 || num[c] == 4 || num[d] == 4)
        return 1;
    if (num[a] == 3 || num[b] == 3 || num[c] == 3 || num[d] == 3)
        return 2;
    if (num[a] == 1 && num[b] == 1 && num[c] == 1 && num[d] == 1)
        return 4;
    if (num[a] == 1 || num[b] == 1 || num[c] == 1 || num[d] == 1)
        return 3;
    else
        return 2;
}

int main(void) {
    int m, n, i;
    if (scanf("%d%d", &m, &n) != 2) return 0;
    for (i = 0;; i++) {
        if (cnt_kind(m + i) == n)
            break;
    }
    printf("%d %04d", i, m + i);
    return 0;
}
