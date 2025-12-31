/* L2-003 月饼：按单价（总售价/库存量）降序贪心 */
#include <stdio.h>
#include <stdlib.h>

static double stock[1005], price[1005];
static int idx[1005];

static int cmp(const void *pa, const void *pb) {
    int a = *(const int *)pa, b = *(const int *)pb;
    double ra = price[a] / stock[a];
    double rb = price[b] / stock[b];
    if (ra > rb) return -1;
    if (ra < rb) return 1;
    return 0;
}

int main(void) {
    int N;
    double D;
    if (scanf("%d %lf", &N, &D) != 2) return 0;

    for (int i = 0; i < N; ++i) scanf("%lf", &stock[i]);
    for (int i = 0; i < N; ++i) scanf("%lf", &price[i]);
    for (int i = 0; i < N; ++i) idx[i] = i;

    qsort(idx, (size_t)N, sizeof(int), cmp);

    double rem = D, ans = 0.0;
    for (int k = 0; k < N && rem > 0; ++k) {
        int i = idx[k];
        double take = stock[i] < rem ? stock[i] : rem;
        ans += take * (price[i] / stock[i]);
        rem -= take;
    }
    printf("%.2f\n", ans);
    return 0;
}
