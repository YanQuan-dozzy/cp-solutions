#include <stdio.h>
#include <limits.h>

#define MAXN 1005

static long long a[MAXN];

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    if (n <= 0) return 0;

    long long sum = 0, mx = LLONG_MIN, mn = LLONG_MAX;
    for (int i = 0; i < n; ++i) {
        scanf("%lld", &a[i]);
        sum += a[i];
        if (a[i] > mx) mx = a[i];
        if (a[i] < mn) mn = a[i];
    }

    long long avg = sum / n;
    printf("%lld %lld %lld\n", mx, mn, avg);

    double avgd = (double)sum / n;
    int first = 1;
    for (int i = 0; i < n; ++i) {
        if ((double)a[i] > 2.9 * avgd) {
            if (!first) putchar(' ');
            printf("%d", i + 1);
            first = 0;
        }
    }
    if (first) puts("Normal");
    else putchar('\n');
    return 0;
}
