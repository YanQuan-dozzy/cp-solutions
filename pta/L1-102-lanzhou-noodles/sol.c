#include <stdio.h>

#define MAXN 100005

static double a[MAXN];
static int e[MAXN];

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) scanf("%lf", &a[i]);
    double sum = 0.0;
    int b, c;
    while (scanf("%d %d", &b, &c) == 2) {
        if (!b) break;
        sum += a[b - 1] * c;
        e[b - 1] += c;
    }
    for (int i = 0; i < n; ++i) printf("%d\n", e[i]);
    printf("%.2f", sum);
    return 0;
}
