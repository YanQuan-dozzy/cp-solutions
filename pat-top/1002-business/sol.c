#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

typedef struct {
    long long P, L, D;
} Proj;

static int cmpProj(const void* a, const void* b) {
    const Proj* x = (const Proj*)a;
    const Proj* y = (const Proj*)b;
    if (x->D < y->D) return -1;
    if (x->D > y->D) return 1;
    return 0;
}

#define MAXN 55
#define MAXS 200005

/* 与 C++ 版一致：状态的键是真实天数 t。压缩劣状态后天数信息必须保留，
   所以用两根平行数组保存稀疏状态 (t[i], val[i])。 */
static long long stT[MAXS], stV[MAXS];
static long long nT[MAXS * 2], nV[MAXS * 2];

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    static Proj a[MAXN];
    for (int i = 0; i < n; ++i)
        scanf("%lld %lld %lld", &a[i].P, &a[i].L, &a[i].D);
    qsort(a, n, sizeof(Proj), cmpProj);

    int S = 1;
    stT[0] = 0;
    stV[0] = 0;

    for (int i = 0; i < n; ++i) {
        /* 先整体拷贝（不接这个项目），再尝试接上去 */
        int N2 = S;
        for (int k = 0; k < S; ++k) { nT[k] = stT[k]; nV[k] = stV[k]; }
        for (int k = 0; k < S; ++k) {
            if (stT[k] + a[i].L > a[i].D) continue;
            long long tt = stT[k] + a[i].L;
            long long vv = stV[k] + a[i].P;
            int hit = -1;
            for (int q2 = 0; q2 < N2; ++q2)
                if (nT[q2] == tt) { hit = q2; break; }
            if (hit >= 0) {
                if (vv > nV[hit]) nV[hit] = vv;
            } else {
                nT[N2] = tt; nV[N2] = vv; ++N2;
            }
        }
        /* 按 t 升序排序后做支配剪枝：t 更大而利润不更大的一定被支配 */
        for (int x = 1; x < N2; ++x) {
            long long kt = nT[x], kv = nV[x];
            int y = x - 1;
            while (y >= 0 && nT[y] > kt) { nT[y + 1] = nT[y]; nV[y + 1] = nV[y]; --y; }
            nT[y + 1] = kt; nV[y + 1] = kv;
        }
        long long best = LLONG_MIN;
        int w = 0;
        for (int k = 0; k < N2; ++k) {
            if (w > 0 && nV[k] <= best) continue;
            best = nV[k];
            stT[w] = nT[k]; stV[w] = nV[k];
            ++w;
        }
        S = w;
    }

    long long ans = 0;
    for (int k = 0; k < S; ++k)
        if (stV[k] > ans) ans = stV[k];
    printf("%lld\n", ans);
    return 0;
}
