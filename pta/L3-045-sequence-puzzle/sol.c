#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* L3-045 序列谜题 —— 函数图剥叶 + 树上按取值累乘 + 环上枚举 */

#define MOD 998244353

static int *a, *indeg_, *cstart, *ccnt, *cflat, *queue_, *order_, *F_, *pos_, *vis_, *onCycle;
static int *S;
static int n;

int main(void)
{
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        if (scanf("%d", &n) != 1) return 0;

        a = (int *)malloc(sizeof(int) * (size_t)n);
        indeg_ = (int *)calloc((size_t)n, sizeof(int));
        ccnt = (int *)calloc((size_t)(n + 1), sizeof(int));
        cstart = (int *)malloc(sizeof(int) * (size_t)(n + 1));
        cflat = (int *)malloc(sizeof(int) * (size_t)n);
        queue_ = (int *)malloc(sizeof(int) * (size_t)(n + 1));
        order_ = (int *)malloc(sizeof(int) * (size_t)n);
        F_ = (int *)malloc(sizeof(int) * (size_t)n);
        pos_ = (int *)calloc((size_t)n, sizeof(int));
        vis_ = (int *)calloc((size_t)n, sizeof(int));
        onCycle = (int *)malloc(sizeof(int) * (size_t)n);
        S = (int *)calloc((size_t)n * (size_t)n, sizeof(int));
        if (!a || !S) return 0;

        for (int i = 0; i < n; ++i) {
            scanf("%d", &a[i]);
            --a[i];
            indeg_[a[i]]++;
            ccnt[a[i]]++;
            onCycle[i] = 1;
        }

        cstart[0] = 0;
        for (int i = 0; i < n; ++i) cstart[i + 1] = cstart[i] + ccnt[i];
        {
            int *fillp = (int *)malloc(sizeof(int) * (size_t)(n + 1));
            memcpy(fillp, cstart, sizeof(int) * (size_t)(n + 1));
            for (int i = 0; i < n; ++i) cflat[fillp[a[i]]++] = i;
            free(fillp);
        }

        int on = 0;
        {
            int qh = 0, qt = 0;
            for (int i = 0; i < n; ++i) if (indeg_[i] == 0) queue_[qt++] = i;
            while (qh < qt) {
                int u = queue_[qh++];
                order_[on++] = u;
                int v = a[u];
                if (--indeg_[v] == 0) queue_[qt++] = v;
            }
        }
        for (int i = 0; i < on; ++i) onCycle[order_[i]] = 0;

        for (int oi = 0; oi < on; ++oi) {
            int u = order_[oi];
            for (int q = 0; q < n; ++q) F_[q] = 1;
            for (int e = cstart[u]; e < cstart[u + 1]; ++e) {
                int c = cflat[e];
                const int *sc = S + (size_t)c * (size_t)n;
                for (int q = 0; q < n; ++q)
                    F_[q] = (int)((long long)F_[q] * sc[q] % MOD);
            }
            int *Su = S + (size_t)u * (size_t)n;
            for (int r = 0; r < n; ++r) {
                int q = a[r];
                int v = Su[q] + F_[r];
                if (v >= MOD) v -= MOD;
                Su[q] = v;
            }
        }

        /* 找所有环 */
        int ncyc = 0;
        int **cycArr = (int **)malloc(sizeof(int *) * (size_t)n);
        int *cycLen = (int *)malloc(sizeof(int) * (size_t)n);
        for (int i = 0; i < n; ++i) {
            if (onCycle[i] && !vis_[i]) {
                int *cyc = (int *)malloc(sizeof(int) * (size_t)n);
                int len = 0, u = i;
                while (!vis_[u]) {
                    vis_[u] = 1;
                    pos_[u] = len;
                    cyc[len++] = u;
                    u = a[u];
                }
                cycArr[ncyc] = cyc;
                cycLen[ncyc] = len;
                ncyc++;
            }
        }

        long long ans = 1;
        for (int ci = 0; ci < ncyc; ++ci) {
            int *cyc = cycArr[ci];
            int L = cycLen[ci];
            long long W = 0;
            for (int dj = 0; dj < ncyc; ++dj) {
                int *dc = cycArr[dj];
                int M = cycLen[dj];
                if (L % M) continue;
                for (int ti = 0; ti < M; ++ti) {
                    int t = dc[ti];
                    int base = pos_[t];
                    long long ways = 1;
                    for (int j = 0; j < L; ++j) {
                        int cj = cyc[j];
                        int tj = dc[(base + j) % M];
                        for (int e = cstart[cj]; e < cstart[cj + 1]; ++e) {
                            int k = cflat[e];
                            if (onCycle[k]) continue;
                            ways = ways * S[(size_t)k * (size_t)n + tj] % MOD;
                        }
                    }
                    W += ways;
                    if (W >= MOD) W -= MOD;
                }
            }
            ans = ans * (W % MOD) % MOD;
        }
        printf("%lld\n", ans % MOD);

        for (int i = 0; i < ncyc; ++i) free(cycArr[i]);
        free(cycArr); free(cycLen);
        free(a); free(indeg_); free(ccnt); free(cstart); free(cflat);
        free(queue_); free(order_); free(F_); free(pos_); free(vis_); free(onCycle); free(S);
    }
    return 0;
}
