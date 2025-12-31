#include <stdio.h>
#include <stdlib.h>

#define MAXN 50005
#define SHIFT 1000000
#define SIZE 2000001
#define LIM 1000000

typedef struct { int a, b, c; } Triple;

static unsigned char has[3][SIZE];
static int xs[3][MAXN];
static int cnt[3];
static Triple ans[100005];
static int an = 0;

static int cmp_int(const void *pa, const void *pb) {
    int a = *(const int *)pa, b = *(const int *)pb;
    return (a > b) - (a < b);
}

static int cmp_triple(const void *pa, const void *pb) {
    const Triple *p = (const Triple *)pa;
    const Triple *q = (const Triple *)pb;
    if (p->b != q->b) return (p->b > q->b) - (p->b < q->b);
    return (p->a > q->a) - (p->a < q->a);
}

static int in_range(int x) { return x >= -LIM && x <= LIM; }

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    for (int i = 0; i < n; ++i) {
        int x, y;
        scanf("%d %d", &x, &y);
        int idx = x + SHIFT;
        if (!has[y][idx]) {
            has[y][idx] = 1;
            xs[y][cnt[y]++] = x;
        }
    }

    if (cnt[0] == 0 || cnt[1] == 0 || cnt[2] == 0) {
        printf("-1\n");
        return 0;
    }

    for (int i = 0; i < 3; ++i) qsort(xs[i], (size_t)cnt[i], sizeof(int), cmp_int);

    long long p01 = (long long)cnt[0] * cnt[1];
    long long p12 = (long long)cnt[1] * cnt[2];
    long long p02 = (long long)cnt[0] * cnt[2];
    long long pairs = p01 < p12 ? p01 : p12;
    if (p02 < pairs) pairs = p02;

    if (pairs == p01) {
        for (int ib = 0; ib < cnt[1]; ++ib) {
            int b = xs[1][ib];
            for (int ia = 0; ia < cnt[0]; ++ia) {
                int a = xs[0][ia];
                int c = 2 * b - a;
                if (in_range(c) && has[2][c + SHIFT]) {
                    ans[an].a = a; ans[an].b = b; ans[an].c = c; ++an;
                }
            }
        }
    } else if (pairs == p12) {
        for (int ib = 0; ib < cnt[1]; ++ib) {
            int b = xs[1][ib];
            for (int ic = 0; ic < cnt[2]; ++ic) {
                int c = xs[2][ic];
                int a = 2 * b - c;
                if (in_range(a) && has[0][a + SHIFT]) {
                    ans[an].a = a; ans[an].b = b; ans[an].c = c; ++an;
                }
            }
        }
    } else {
        for (int ia = 0; ia < cnt[0]; ++ia) {
            int a = xs[0][ia];
            for (int ic = 0; ic < cnt[2]; ++ic) {
                int c = xs[2][ic];
                int sum = a + c;
                if ((sum & 1) == 0) {
                    int b = sum / 2;
                    if (in_range(b) && has[1][b + SHIFT]) {
                        ans[an].a = a; ans[an].b = b; ans[an].c = c; ++an;
                    }
                }
            }
        }
    }

    if (an == 0) {
        printf("-1\n");
        return 0;
    }

    qsort(ans, (size_t)an, sizeof(Triple), cmp_triple);
    for (int i = 0; i < an; ++i)
        printf("[%d, 0] [%d, 1] [%d, 2]\n", ans[i].a, ans[i].b, ans[i].c);
    return 0;
}
