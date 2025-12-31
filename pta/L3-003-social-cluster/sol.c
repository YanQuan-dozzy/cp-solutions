#include <stdio.h>
#include <stdlib.h>

static int fa[1005];
static int firstHobby[1001];

static int find(int x) {
    while (x != fa[x]) { fa[x] = fa[fa[x]]; x = fa[x]; }
    return x;
}

static void uni(int a, int b) {
    a = find(a);
    b = find(b);
    if (a != b) fa[a] = b;
}

static int cmp_desc(const void *pa, const void *pb) {
    int a = *(const int *)pa, b = *(const int *)pb;
    return (b > a) - (b < a);
}

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; ++i) fa[i] = i;

    for (int i = 1; i <= n; ++i) {
        int k;
        if (scanf("%d:", &k) != 1) break;
        for (int j = 0; j < k; ++j) {
            int h;
            scanf("%d", &h);
            if (!firstHobby[h]) firstHobby[h] = i;
            else uni(i, firstHobby[h]);
        }
    }

    int *cnt = (int *)calloc((size_t)n + 1, sizeof(int));
    for (int i = 1; i <= n; ++i) ++cnt[find(i)];

    int *sz = (int *)malloc(sizeof(int) * (size_t)n);
    int m = 0;
    for (int i = 1; i <= n; ++i)
        if (cnt[i] > 0) sz[m++] = cnt[i];
    qsort(sz, (size_t)m, sizeof(int), cmp_desc);

    printf("%d\n", m);
    for (int i = 0; i < m; ++i) {
        if (i) printf(" ");
        printf("%d", sz[i]);
    }
    printf("\n");
    return 0;
}
