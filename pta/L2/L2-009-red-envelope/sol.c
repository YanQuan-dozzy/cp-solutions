/* L2-009 抢红包：按收入降序、抢到个数降序、编号升序输出 */
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    long long money;
    int cnt;
} Node;

#define MAXN 10005
static Node p[MAXN];

static int cmp(const void *pa, const void *pb) {
    const Node *a = (const Node *)pa;
    const Node *b = (const Node *)pb;
    if (a->money != b->money) return a->money > b->money ? -1 : 1;
    if (a->cnt != b->cnt) return a->cnt > b->cnt ? -1 : 1;
    return (a->id > b->id) - (a->id < b->id);
}

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    for (int i = 1; i <= n; ++i) {
        p[i].id = i;
        p[i].money = 0;
        p[i].cnt = 0;
    }

    for (int i = 1; i <= n; ++i) {
        int k;
        scanf("%d", &k);
        for (int j = 0; j < k; ++j) {
            int id, v;
            scanf("%d %d", &id, &v);
            p[id].money += v;
            p[i].money -= v;
            ++p[id].cnt;
        }
    }

    qsort(p + 1, (size_t)n, sizeof(Node), cmp);

    for (int i = 1; i <= n; ++i) {
        long long v = p[i].money;
        long long q = v / 100;
        long long r = v % 100;
        if (r < 0) r = -r;
        printf("%d %lld.%02lld\n", p[i].id, q, r);
    }
    return 0;
}
