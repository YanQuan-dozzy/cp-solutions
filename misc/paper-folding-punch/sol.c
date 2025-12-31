/* 折纸打孔（三次折叠）
 * 反向展开：状态 1 的点可能来自 (x,y) 或 (4a-x,y)；状态 2 来自 (x,y) 或 (x,2a-y)；
 * 状态 3 还可能在 x>=a 时来自沿 x+y=2a 对称的 (2a-y,2a-x)。
 * 每个孔最多展开成 8 个坐标，排序去重后输出个数。O(n log n)。
 */
#include <stdio.h>
#include <stdlib.h>

static long long a;
static int pcnt;

typedef struct { long long x, y; } Pt;

static void expand(int s, long long x, long long y, Pt *pts) {
    if (s == 0) {
        pts[pcnt].x = x;
        pts[pcnt].y = y;
        ++pcnt;
        return;
    }
    if (s == 1) {
        expand(0, x, y, pts);
        expand(0, 4 * a - x, y, pts);
    } else if (s == 2) {
        expand(1, x, y, pts);
        expand(1, x, 2 * a - y, pts);
    } else {
        expand(2, x, y, pts);
        if (x >= a) expand(2, 2 * a - y, 2 * a - x, pts);
    }
}

static int cmp_pt(const void *pa, const void *pb) {
    const Pt *p = (const Pt *)pa, *q = (const Pt *)pb;
    if (p->x != q->x) return (p->x > q->x) - (p->x < q->x);
    return (p->y > q->y) - (p->y < q->y);
}

int main(void) {
    int n;
    if (scanf("%lld %d", &a, &n) != 2) return 0;

    Pt *pts = (Pt *)malloc(sizeof(Pt) * (size_t)(8 * (n > 0 ? n : 1)));
    if (!pts) return 0;

    for (int i = 0; i < n; ++i) {
        int s;
        long long x, y;
        scanf("%d %lld %lld", &s, &x, &y);
        expand(s, x, y, pts);
    }

    qsort(pts, (size_t)pcnt, sizeof(Pt), cmp_pt);

    long long uniq = 0;
    for (int i = 0; i < pcnt; ++i) {
        if (i == 0 || pts[i].x != pts[i - 1].x || pts[i].y != pts[i - 1].y) ++uniq;
    }

    printf("%lld\n", uniq);
    free(pts);
    return 0;
}
