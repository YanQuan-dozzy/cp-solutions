#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 超能力者大赛 —— 贪心模拟，对应可读版 sol.cpp 的算法（map 版）
 * C 版：能力值 ≤ 1000 的团体按能力分桶（数组桶），联盟按记录表扫描，
 *       城市内团体用前向链表，避免 STL。 */

#define MAXG 200005
#define MAXM 205
#define INF 1000000000

static int N, M, Me, D;
static int dist_[MAXM][MAXM], hop_[MAXM][MAXM];

static int gcity[MAXG], gnext[MAXG], gbnext[MAXG];
static long long gab[MAXG];
static char galive[MAXG];
static int ghead[MAXM];
static int gcnt;
static int bucketHead[1002];
static int bigs[MAXG];
static int bigcnt;
static int aliveGroups;

static int addGroup(int c, long long a)
{
    int id = gcnt++;
    gcity[id] = c;
    gab[id] = a;
    galive[id] = 1;
    gnext[id] = ghead[c];
    ghead[c] = id;
    if (a <= 1000) {
        gbnext[id] = bucketHead[a];
        bucketHead[a] = id;
    } else {
        gbnext[id] = -1;
        bigs[bigcnt++] = id;
    }
    return id;
}

/* 击败一位对手后：本城所有能力 <= E 的团体立刻合并成一个联盟 */
static void mergeCity(int c, long long E)
{
    long long s = 0;
    int cnt = 0;
    for (int id = ghead[c]; id != -1; id = gnext[id]) {
        if (!galive[id]) continue;
        if (gab[id] <= E) { s += gab[id]; ++cnt; }
    }
    if (cnt <= 1) return;
    for (int id = ghead[c]; id != -1; id = gnext[id])
        if (galive[id] && gab[id] <= E) galive[id] = 0;
    addGroup(c, s);
    aliveGroups -= (cnt - 1);
}

static int onlyGroup(int c)
{
    int found = -1;
    for (int id = ghead[c]; id != -1; id = gnext[id]) {
        if (!galive[id]) continue;
        if (found >= 0) return -1;
        found = id;
    }
    return found;
}

/* 除 lst 城之外，是否还有能力 <= E 的存活团体（不看能否到达） */
static int anyBeatable(int lst, long long E)
{
    int top = (E >= 1000) ? 1000 : (int)E;
    for (int v = top; v >= 1; --v)
        for (int id = bucketHead[v]; id != -1; id = gbnext[id])
            if (galive[id] && gcity[id] != lst) return 1;
    for (int i = 0; i < bigcnt; i++) {
        int id = bigs[i];
        if (galive[id] && gab[id] <= E && gcity[id] != lst) return 1;
    }
    return 0;
}

/* 能力最接近(<=E) -> 最近 -> 途经城市最少 -> 城市编号最小；排除 lst 与不可达 */
static int pickTarget(int cc, int lst, long long E, long long *pab, int *pdist)
{
    int best = -1, bd = INF, bh = 0, bc = 0;
    long long bab = -1;
    for (int i = 0; i < bigcnt; i++) {
        int id = bigs[i];
        if (!galive[id]) continue;
        int c = gcity[id];
        if (c == lst || gab[id] > E) continue;
        int d = dist_[cc][c];
        if (d >= INF) continue;
        int h = hop_[cc][c];
        long long a = gab[id];
        if (a > bab || (a == bab && (d < bd ||
                (d == bd && (h < bh || (h == bh && c < bc)))))) {
            bab = a; bd = d; bh = h; bc = c; best = id;
        }
    }
    if (best >= 0) { *pab = gab[best]; *pdist = bd; return best; }

    int top = (E >= 1000) ? 1000 : (int)E;
    for (int v = top; v >= 1; --v) {
        int bb = -1, ldist = INF, lhop = 0, lcity = 0;
        for (int id = bucketHead[v]; id != -1; id = gbnext[id]) {
            if (!galive[id]) continue;
            int c = gcity[id];
            if (c == lst) continue;
            int d = dist_[cc][c];
            if (d >= INF) continue;
            int h = hop_[cc][c];
            if (bb < 0 || d < ldist ||
                (d == ldist && (h < lhop || (h == lhop && c < lcity)))) {
                bb = id; ldist = d; lhop = h; lcity = c;
            }
        }
        if (bb >= 0) { *pab = gab[bb]; *pdist = ldist; return bb; }
    }
    return -1;
}

int main(void)
{
    if (scanf("%d %d %d %d", &N, &M, &Me, &D) != 4) return 0;

    for (int i = 0; i <= M; i++) ghead[i] = -1;
    for (int i = 0; i <= 1000; i++) bucketHead[i] = -1;

    int curCity = 0;
    long long E = 0;
    for (int i = 0; i < N; ++i) {
        int c; long long a;
        scanf("%d %lld", &c, &a);
        if (i == 0) { curCity = c; E = a; }
        else addGroup(c, a);
    }
    aliveGroups = N - 1;

    for (int i = 0; i < M; ++i) {
        for (int j = 0; j < M; ++j) { dist_[i][j] = INF; hop_[i][j] = 0; }
        dist_[i][i] = 0;
    }
    for (int e = 0; e < Me; ++e) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);
        if (w < dist_[u][v]) {
            dist_[u][v] = dist_[v][u] = w;
            hop_[u][v] = hop_[v][u] = 1;
        }
    }
    for (int k = 0; k < M; ++k)
        for (int i = 0; i < M; ++i) {
            if (dist_[i][k] >= INF) continue;
            for (int j = 0; j < M; ++j) {
                if (dist_[k][j] >= INF) continue;
                int nd = dist_[i][k] + dist_[k][j];
                int nh = hop_[i][k] + hop_[k][j];
                if (nd < dist_[i][j] || (nd == dist_[i][j] && nh < hop_[i][j])) {
                    dist_[i][j] = nd;
                    hop_[i][j] = nh;
                }
            }
        }

    if (aliveGroups == 0) { printf("WIN on day 1 with %lld!\n", E); return 0; }

    int lst = -1;
    long long f = 0;

    for (;;) {
        long long day = f + 1;
        if (day > D) { printf("Game over with %lld.\n", E); return 0; }

        if (!anyBeatable(lst, E)) { printf("Lose on day %lld with %lld.\n", day, E); return 0; }

        long long tgtAb = 0;
        int tgtD = 0;
        int tgt = pickTarget(curCity, lst, E, &tgtAb, &tgtD);
        if (tgt < 0) { printf("Game over with %lld.\n", E); return 0; }

        long long fightDay = day + tgtD;
        if (fightDay > (long long)D + 1) { printf("Game over with %lld.\n", E); return 0; }
        if (tgtD > 0) printf("Move from %d to %d.\n", curCity, gcity[tgt]);
        curCity = gcity[tgt];
        if (fightDay > D) { printf("Game over with %lld.\n", E); return 0; }

        lst = curCity;
        E += gab[tgt];
        printf("Get %lld at %d on day %lld.\n", gab[tgt], curCity, fightDay);
        galive[tgt] = 0;
        --aliveGroups;
        f = fightDay;
        if (aliveGroups == 0) { printf("WIN on day %lld with %lld!\n", f, E); return 0; }
        mergeCity(curCity, E);

        long long nd = f + 1;
        if (nd > D) { printf("Game over with %lld.\n", E); return 0; }
        int only = onlyGroup(curCity);
        if (only >= 0 && gab[only] <= E) {
            E += gab[only];
            printf("Get %lld at %d on day %lld.\n", gab[only], curCity, nd);
            galive[only] = 0;
            --aliveGroups;
            f = nd;
            if (aliveGroups == 0) { printf("WIN on day %lld with %lld!\n", f, E); return 0; }
        }
    }
}
