/* L2-020 功夫传人：BFS 逐层衰减，得道者按倍数累加，long double 计算 */
#include <stdio.h>
#include <stdlib.h>

static int *cstart;   /* 每个结点的孩子区间起点（长度 N+1） */
static int *clist;
static long long *mult;
static long double *power_;
static int *queue_;

int main(void) {
    int N;
    long double Z, r;
    char zbuf[64], rbuf[64];
    if (scanf("%d %63s %63s", &N, zbuf, rbuf) != 3) return 0;
    Z = strtold(zbuf, NULL);
    r = strtold(rbuf, NULL);

    cstart = (int *)malloc(sizeof(int) * (size_t)(N + 1));
    clist = (int *)malloc(sizeof(int) * (size_t)(N > 0 ? N : 1));
    mult = (long long *)malloc(sizeof(long long) * (size_t)N);
    power_ = (long double *)malloc(sizeof(long double) * (size_t)N);
    queue_ = (int *)malloc(sizeof(int) * (size_t)N);

    int ec = 0;
    for (int i = 0; i < N; ++i) {
        int K;
        scanf("%d", &K);
        cstart[i] = ec;
        if (K == 0) {
            scanf("%lld", &mult[i]);
        } else {
            mult[i] = 1;
            for (int j = 0; j < K; ++j) {
                int c;
                scanf("%d", &c);
                clist[ec++] = c;
            }
        }
    }
    cstart[N] = ec;

    long double factor = 1.0L - r / 100.0L;
    for (int i = 0; i < N; ++i) power_[i] = 0.0L;
    power_[0] = Z;

    int qh = 0, qt = 0;
    queue_[qt++] = 0;
    long double answer = 0.0L;

    while (qh < qt) {
        int u = queue_[qh++];
        if (cstart[u] == cstart[u + 1]) {
            answer += power_[u] * (long double)mult[u];
        } else {
            for (int e = cstart[u]; e < cstart[u + 1]; ++e) {
                int v = clist[e];
                power_[v] = power_[u] * factor;
                queue_[qt++] = v;
            }
        }
    }

    printf("%lld\n", (long long)answer);
    return 0;
}
