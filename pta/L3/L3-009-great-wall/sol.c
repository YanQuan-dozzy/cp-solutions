#include <stdio.h>
#include <stdlib.h>

typedef long long ll;
typedef struct { ll x, y; } Pt;

static __int128 cross3(const Pt *a, const Pt *b, const Pt *c) {
    return (__int128)(b->x - a->x) * (c->y - a->y) - (__int128)(b->y - a->y) * (c->x - a->x);
}

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    Pt *p = (Pt *)malloc(sizeof(Pt) * (size_t)(n > 0 ? n : 1));
    for (int i = 0; i < n; ++i) scanf("%lld %lld", &p[i].x, &p[i].y);

    int *st = (int *)malloc(sizeof(int) * (size_t)(n > 0 ? n : 1));
    int top = 0;
    for (int i = 0; i < n; ++i) {
        while (top >= 2 &&
               cross3(&p[st[top - 2]], &p[st[top - 1]], &p[i]) <= 0)
            --top;
        st[top++] = i;
    }
    printf("%d\n", top - 1);
    return 0;
}
