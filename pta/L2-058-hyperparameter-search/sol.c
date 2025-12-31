#include <stdio.h>
#include <stdlib.h>

static int *c;
static int *ord;

static int cmp_ord(const void *pa, const void *pb) {
    int a = *(const int *)pa, b = *(const int *)pb;
    if (c[a] != c[b]) return (c[a] > c[b]) - (c[a] < c[b]);
    return (a > b) - (a < b);
}

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    c = (int *)malloc(sizeof(int) * (size_t)n);
    ord = (int *)malloc(sizeof(int) * (size_t)n);
    int *sv = (int *)malloc(sizeof(int) * (size_t)n);
    if (!c || !ord || !sv) return 0;

    for (int i = 0; i < n; ++i) scanf("%d", &c[i]);

    int mx = c[0];
    for (int i = 1; i < n; ++i)
        if (c[i] > mx) mx = c[i];

    int first = 1;
    for (int i = 0; i < n; ++i)
        if (c[i] == mx) {
            if (!first) putchar(' ');
            printf("%d", i + 1);
            first = 0;
        }
    putchar('\n');

    for (int i = 0; i < n; ++i) ord[i] = i;
    qsort(ord, (size_t)n, sizeof(int), cmp_ord);
    for (int i = 0; i < n; ++i) sv[i] = c[ord[i]];

    int m;
    scanf("%d", &m);
    while (m--) {
        int x;
        scanf("%d", &x);
        int lo = 0, hi = n;                 /* 第一个 > x 的位置 */
        while (lo < hi) {
            int mid = (lo + hi) >> 1;
            if (sv[mid] <= x) lo = mid + 1;
            else hi = mid;
        }
        printf("%d\n", lo < n ? ord[lo] + 1 : 0);
    }

    free(c); free(ord); free(sv);
    return 0;
}
