#include <stdio.h>
#include <string.h>

#define LIM 10000

static int cc[LIM + 1];
static int used[LIM + 1];

static int pingfanghe(int x) {
    if (x == LIM) return 1;
    int a1 = x / 1000;
    int a2 = x / 100 % 10;
    int a3 = x % 100 / 10;
    int a4 = x % 10;
    return a1 * a1 + a2 * a2 + a3 * a3 + a4 * a4;
}

static int sushu(int x) {
    if (x == 1) return 0;
    for (int i = 2; (long long)i * i <= x; ++i)
        if (x % i == 0) return 0;
    return 1;
}

int main(void) {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= LIM; ++i) cc[i] = pingfanghe(i);

    /* used[v]：区间 [n,m] 内是否有某个数的各位平方和等于 v
       等价于原 duli() 的线性查找，但整体 O(m) 而非 O((m-n)^2) */
    for (int i = n; i <= m; ++i) used[cc[i]] = 1;

    int flag = 0;
    int path[LIM + 1];
    for (int i = n; i <= m; ++i) {
        if (used[i]) continue; /* 有别的数平方和是它 -> 不独立 */

        /* 判断幸福数：沿平方和链走，看是否到 1；一旦出现重复值即为环 */
        int a = i, len = 0, cyc = 0;
        while (cc[a] != 1) {
            int v = cc[a];
            for (int j = 0; j < len; ++j)
                if (path[j] == v) { cyc = 1; break; }
            if (cyc) break;
            path[len++] = v;
            a = v;
        }
        if (cyc) continue;

        printf("%d ", i);
        int count = 1, x = i;
        while (pingfanghe(x) != 1) {
            ++count;
            x = pingfanghe(x);
        }
        if (sushu(i)) count *= 2;
        printf("%d\n", count);
        flag = 1;
    }
    if (!flag) printf("SAD");
    return 0;
}
