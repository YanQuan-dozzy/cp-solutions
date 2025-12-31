#include <stdio.h>
#include <stdlib.h>

typedef struct { int t, d; } Ev;

static Ev ev[200005];

static int cmp(const void *pa, const void *pb) {
    const Ev *a = (const Ev *)pa;
    const Ev *b = (const Ev *)pb;
    if (a->t != b->t) return (a->t > b->t) - (a->t < b->t);
    return (a->d > b->d) - (a->d < b->d);   /* 同一时刻 -1 先于 +1 */
}

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    for (int i = 0; i < n; ++i) {
        int h1, m1, s1, h2, m2, s2;
        scanf("%d:%d:%d %d:%d:%d", &h1, &m1, &s1, &h2, &m2, &s2);
        int st = h1 * 3600 + m1 * 60 + s1;
        int en = h2 * 3600 + m2 * 60 + s2;
        ev[2 * i].t = st;     ev[2 * i].d = +1;
        ev[2 * i + 1].t = en + 1; ev[2 * i + 1].d = -1;
    }

    qsort(ev, (size_t)(2 * n), sizeof(Ev), cmp);

    int cur = 0, ans = 0;
    for (int i = 0; i < 2 * n; ++i) {
        cur += ev[i].d;
        if (cur > ans) ans = cur;
    }
    printf("%d\n", ans);
    return 0;
}
