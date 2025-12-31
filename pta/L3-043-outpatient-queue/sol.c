/* L3-043 门诊预约排队系统 —— C 版
 * 思路与 C++ 版一致：按实际时间推进，老人(>=80)/普通各维护一个按预约号升序的最小堆，
 * 被叫走的人用 served 标记惰性删除。整体 O(n log n)。 */
#include <stdio.h>
#include <stdlib.h>

#define MAXN 10005

typedef struct {
    int book;   /* 预约号 */
    int idx;    /* 患者下标 */
} Node;

static Node elderHeap[MAXN], normalHeap[MAXN];
static int elderSize = 0, normalSize = 0;

static int arrival[MAXN], bookOf[MAXN], ageOf[MAXN], served[MAXN], ownerOf[MAXN];
static char ids[MAXN][8];

static int less(const Node *a, const Node *b) {
    if (a->book != b->book) return a->book < b->book;
    return a->idx < b->idx;
}

static void push(Node *h, int *sz, Node v) {
    int i = (*sz)++;
    h[i] = v;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (less(&h[i], &h[p])) {
            Node t = h[i]; h[i] = h[p]; h[p] = t;
            i = p;
        } else break;
    }
}

static void popTop(Node *h, int *sz) {
    h[0] = h[--(*sz)];
    int i = 0;
    for (;;) {
        int l = 2 * i + 1, r = l + 1, m = i;
        if (l < *sz && less(&h[l], &h[m])) m = l;
        if (r < *sz && less(&h[r], &h[m])) m = r;
        if (m == i) break;
        Node t = h[i]; h[i] = h[m]; h[m] = t;
        i = m;
    }
}

/* 弹出已被叫走的堆顶 */
static void clean(Node *h, int *sz) {
    while (*sz > 0 && served[h[0].idx]) popTop(h, sz);
}

/* 若某患者已在堆里且被叫走，惰性删除会在 clean 时处理；这里只需返回有效堆顶下标 */
static int topIdx(Node *h, int *sz) {
    clean(h, sz);
    return (*sz > 0) ? h[0].idx : -1;
}

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    for (int i = 0; i <= n; ++i) ownerOf[i] = -1, served[i] = 0;

    for (int i = 0; i < n; ++i) {
        scanf("%d %d %7s %d", &arrival[i], &bookOf[i], ids[i], &ageOf[i]);
        ownerOf[bookOf[i]] = i;
    }

    int p = 0, done = 0, t = 1;

    while (done < n) {
        while (p < n && arrival[p] <= t) {
            Node v = {bookOf[p], p};
            if (ageOf[p] >= 80) push(elderHeap, &elderSize, v);
            else push(normalHeap, &normalSize, v);
            ++p;
        }

        int who = -1;
        if (t >= 1 && t <= n) {
            int o = ownerOf[t];
            if (o != -1 && !served[o] && arrival[o] <= t) who = o;
        }
        if (who == -1) who = topIdx(elderHeap, &elderSize);
        if (who == -1) who = topIdx(normalHeap, &normalSize);

        if (who == -1) {
            if (p < n) { t = arrival[p]; continue; }
            break;
        }

        served[who] = 1;
        printf("%d %s\n", t, ids[who]);
        ++done;
        ++t;
    }
    return 0;
}
