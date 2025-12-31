#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* L3-044 花砖物语 —— Hopcroft-Karp 最大匹配 */

#define INF 1000000000

static int *start_, *flat_, *matchL, *matchR, *dist_, *it_, *chosen, *path_, *queue_;
static int distNil;

static int bfsPhase(int n)
{
    int qh = 0, qt = 0;
    for (int u = 1; u <= n; ++u) {
        if (matchL[u] == 0) { dist_[u] = 0; queue_[qt++] = u; }
        else dist_[u] = INF;
    }
    distNil = INF;
    while (qh < qt) {
        int u = queue_[qh++];
        if (dist_[u] >= distNil) continue;
        for (int e = start_[u]; e < start_[u + 1]; ++e) {
            int v = flat_[e];
            int u2 = matchR[v];
            if (u2 == 0) {
                if (dist_[u] + 1 < distNil) distNil = dist_[u] + 1;
            } else if (dist_[u2] == INF) {
                dist_[u2] = dist_[u] + 1;
                queue_[qt++] = u2;
            }
        }
    }
    return distNil != INF;
}

static int dfsAug(int n, int startU)
{
    int pn = 0;
    path_[pn++] = startU;
    while (pn > 0) {
        int u = path_[pn - 1];
        int pushed = 0;
        while (it_[u] < start_[u + 1]) {
            int v = flat_[it_[u]++];
            int u2 = matchR[v];
            if (u2 == 0) {
                if (dist_[u] + 1 != distNil) continue;
                chosen[u] = v;
                for (int x = 0; x < pn; ++x) {
                    matchL[path_[x]] = chosen[path_[x]];
                    matchR[chosen[path_[x]]] = path_[x];
                }
                return 1;
            }
            if (dist_[u2] == dist_[u] + 1) {
                chosen[u] = v;
                path_[pn++] = u2;
                pushed = 1;
                break;
            }
        }
        if (!pushed) {
            dist_[u] = INF;
            --pn;
        }
    }
    (void)n;
    return 0;
}

int main(void)
{
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        if (scanf("%d", &n) != 1) return 0;

        int sz = n + 2;
        int *deg = (int *)calloc((size_t)sz, sizeof(int));
        int *rs = (int *)malloc(sizeof(int) * (size_t)n);
        int *bs = (int *)malloc(sizeof(int) * (size_t)n);
        for (int i = 0; i < n; ++i) {
            scanf("%d %d", &rs[i], &bs[i]);
            ++deg[rs[i]];
        }

        start_ = (int *)malloc(sizeof(int) * (size_t)(n + 2));
        flat_ = (int *)malloc(sizeof(int) * (size_t)(n > 0 ? n : 1));
        {
            int acc = 0;
            for (int i = 0; i <= n; ++i) { start_[i] = acc; acc += deg[i]; }
            start_[n + 1] = n;
            int *fillp = (int *)malloc(sizeof(int) * (size_t)(n + 2));
            memcpy(fillp, start_, sizeof(int) * (size_t)(n + 2));
            for (int i = 0; i < n; ++i) flat_[fillp[rs[i]]++] = bs[i];
            free(fillp);
        }

        matchL = (int *)calloc((size_t)sz, sizeof(int));
        matchR = (int *)calloc((size_t)sz, sizeof(int));
        dist_ = (int *)malloc(sizeof(int) * (size_t)sz);
        it_ = (int *)malloc(sizeof(int) * (size_t)sz);
        chosen = (int *)calloc((size_t)sz, sizeof(int));
        path_ = (int *)malloc(sizeof(int) * (size_t)sz);
        queue_ = (int *)malloc(sizeof(int) * (size_t)sz);

        int matching = 0;
        while (bfsPhase(n)) {
            memcpy(it_, start_, sizeof(int) * (size_t)sz);
            for (int u = 1; u <= n; ++u)
                if (matchL[u] == 0 && dfsAug(n, u)) ++matching;
        }

        printf("%d\n", n + matching);

        free(deg); free(rs); free(bs);
        free(start_); free(flat_); free(matchL); free(matchR);
        free(dist_); free(it_); free(chosen); free(path_); free(queue_);
    }
    return 0;
}
