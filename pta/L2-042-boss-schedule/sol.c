#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char s[12];
    char e[12];
} Seg;

static int cmp(const void *pa, const void *pb) {
    const Seg *a = (const Seg *)pa;
    const Seg *b = (const Seg *)pb;
    int c = strcmp(a->s, b->s);
    if (c) return c;
    return strcmp(a->e, b->e);
}

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    Seg *v = (Seg *)malloc(sizeof(Seg) * (size_t)(n + 2));
    if (!v) return 0;

    strcpy(v[0].s, "00:00:00");
    strcpy(v[0].e, "00:00:00");
    for (int i = 0; i < n; ++i) {
        char dash[8];
        scanf("%11s %7s %11s", v[i + 1].s, dash, v[i + 1].e);
    }
    strcpy(v[n + 1].s, "23:59:59");
    strcpy(v[n + 1].e, "23:59:59");

    qsort(v, (size_t)(n + 2), sizeof(Seg), cmp);

    for (int i = 0; i + 1 < n + 2; ++i)
        if (strcmp(v[i].e, v[i + 1].s) != 0)
            printf("%s - %s\n", v[i].e, v[i + 1].s);

    free(v);
    return 0;
}
