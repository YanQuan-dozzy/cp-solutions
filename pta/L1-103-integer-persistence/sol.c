#include <stdio.h>

static int persistence(long long x) {
    int steps = 0;
    while (x >= 10) {
        long long product = 1;
        while (x > 0) {
            product *= x % 10;
            x /= 10;
        }
        x = product;
        ++steps;
    }
    return steps;
}

int main(void) {
    long long a, b;
    if (scanf("%lld %lld", &a, &b) != 2) return 0;

    int maxPersistence = -1;
    long long ans[1024];
    int cnt = 0;

    for (long long x = a; x <= b; ++x) {
        int p = persistence(x);
        if (p > maxPersistence) {
            maxPersistence = p;
            cnt = 0;
            ans[cnt++] = x;
        } else if (p == maxPersistence) {
            if (cnt < 1024) ans[cnt++] = x;
        }
    }

    printf("%d\n", maxPersistence);
    for (int i = 0; i < cnt; ++i) {
        if (i) putchar(' ');
        printf("%lld", ans[i]);
    }
    putchar('\n');
    return 0;
}
