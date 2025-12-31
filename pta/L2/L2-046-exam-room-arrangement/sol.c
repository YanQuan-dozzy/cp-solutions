#include <stdio.h>
#include <stdlib.h>

#define MAXN 5005

static char name[MAXN][8];
static int rem[MAXN];    /* 每所学校人数除以 C 的余数 */
static int sc[MAXN];     /* 已开赛场已占用的人数 */

static int cmp_desc(const void *pa, const void *pb) {
    int a = *(const int *)pa, b = *(const int *)pb;
    if (a < b) return 1;
    if (a > b) return -1;
    return 0;
}

int main(void) {
    int n, c;
    if (scanf("%d %d", &n, &c) != 2) return 0;

    long long res = 0;
    int rn = 0;
    for (int i = 0; i < n; ++i) {
        int x;
        scanf("%7s %d", name[i], &x);
        printf("%s %d\n", name[i], (x + c - 1) / c);
        res += x / c;
        if (x % c) rem[rn++] = x % c;
    }

    /* 依次取出最大余数：排序降序与反复取大根堆顶等价 */
    qsort(rem, (size_t)rn, sizeof(int), cmp_desc);

    int sn = 0;
    for (int k = 0; k < rn; ++k) {
        int t = rem[k];
        int ok = 0;
        for (int i = 0; i < sn; ++i) {
            if (t <= c - sc[i]) {
                ok = 1;
                sc[i] += t;
                break;
            }
        }
        if (!ok) {
            sc[sn++] = t;
            ++res;
        }
    }

    printf("%lld", res);
    return 0;
}
