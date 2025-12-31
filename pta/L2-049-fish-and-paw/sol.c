#include <stdio.h>
#include <stdlib.h>

static int *head;   /* 每种物品的拥有者链表头 */
static int *nxt;    /* 链表 next */
static int *val;    /* 链表里存的人编号 */
static int cap = 0, tot = 0;

static void grow(void) {
    int nc = cap ? cap * 2 : 1024;
    int *nn = (int *)realloc(nxt, sizeof(int) * (size_t)nc);
    int *nv = (int *)realloc(val, sizeof(int) * (size_t)nc);
    if (!nn || !nv) exit(1);
    nxt = nn;
    val = nv;
    cap = nc;
}

static void add(int item, int person) {
    if (tot == cap) grow();
    val[tot] = person;
    nxt[tot] = head[item];
    head[item] = tot;
    ++tot;
}

int main(void) {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    head = (int *)malloc(sizeof(int) * (size_t)(m + 1));
    if (!head) return 0;
    for (int i = 0; i <= m; ++i) head[i] = -1;

    for (int i = 1; i <= n; ++i) {
        int k;
        scanf("%d", &k);
        for (int j = 0; j < k; ++j) {
            int x;
            scanf("%d", &x);
            add(x, i);
        }
    }

    int *mark = (int *)calloc((size_t)(n + 1), sizeof(int));
    if (!mark) return 0;

    int q, stamp = 0;
    scanf("%d", &q);
    for (int t = 0; t < q; ++t) {
        int a, b;
        scanf("%d %d", &a, &b);
        ++stamp;
        for (int e = head[a]; e != -1; e = nxt[e]) mark[val[e]] = stamp;
        int cnt = 0;
        for (int e = head[b]; e != -1; e = nxt[e])
            if (mark[val[e]] == stamp) ++cnt;
        printf("%d\n", cnt);
    }

    free(head); free(mark); free(nxt); free(val);
    return 0;
}
