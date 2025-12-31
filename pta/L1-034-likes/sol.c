#include <stdio.h>

static int a[1001];

int main(void) {
    int n, m, x;
    int mnum = 0, num = 0, k = 0;
    if (scanf("%d", &n) != 1) return 0;
    while (n--) {
        if (scanf(" %d", &m) != 1) break;
        for (int i = 0; i < m; i++) {
            scanf(" %d", &x);
            if (x > k) k = x;
            a[x]++;
        }
    }
    for (int i = 0; i <= k; i++) {
        if (a[i] >= mnum) {
            mnum = a[i];
            num = i;
        }
    }
    printf("%d %d", num, mnum);
    return 0;
}
