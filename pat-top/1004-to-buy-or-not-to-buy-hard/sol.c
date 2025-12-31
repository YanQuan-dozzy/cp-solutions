#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <math.h>

/* DFS + 「最受约束颜色优先」+ 多重下界剪枝 */

#define C 62

static int need_[C], have_[C];
static int m;                       /* 过滤后的串数 */
static int cnts[105][C];            /* 每串的颜色计数（超过需求的截断） */
static int lenv[105];
static char banned[105];
static double unitLB[C];
static int bestv = INT_MAX;
static char target[1005];
static int targetLen;

static int idOf(int ch) {
    if (ch >= '0' && ch <= '9') return ch - '0';
    if (ch >= 'a' && ch <= 'z') return 10 + ch - 'a';
    return 36 + ch - 'A';
}

static int deficit(void) {
    int d = 0;
    for (int c = 0; c < C; ++c)
        if (have_[c] < need_[c]) d += need_[c] - have_[c];
    return d;
}

static void dfs(int cost) {
    if (cost >= bestv) return;
    int d = deficit();
    if (d == 0) { bestv = cost; return; }

    double lb = cost + d;
    for (int c = 0; c < C; ++c) {
        int df = need_[c] - have_[c];
        if (df > 0) {
            double v = cost + (double)df * unitLB[c];
            if (v > lb) lb = v;
        }
    }
    if (lb >= bestv) return;

    int color = -1, cand = INT_MAX;
    for (int c = 0; c < C; ++c) {
        if (have_[c] >= need_[c]) continue;
        int tot = 0;
        for (int i = 0; i < m && tot < cand; ++i)
            if (!banned[i] && cnts[i][c]) ++tot;
        if (tot < cand) { cand = tot; color = c; if (!cand) break; }
    }
    if (!cand) return;

    for (int i = 0; i < m; ++i) {
        if (banned[i] || !cnts[i][color]) continue;
        if (cost + lenv[i] >= bestv) continue;
        banned[i] = 1;
        for (int c = 0; c < C; ++c) have_[c] += cnts[i][c];
        dfs(cost + lenv[i]);
        for (int c = 0; c < C; ++c) have_[c] -= cnts[i][c];
        banned[i] = 0;
    }
}

int main(void) {
    int N;
    if (scanf("%s %d", target, &N) != 2) return 0;
    targetLen = (int)strlen(target);

    memset(need_, 0, sizeof need_);
    for (int i = 0; target[i]; ++i) need_[idOf(target[i])]++;

    static char raw[105][1005];
    for (int i = 0; i < N; ++i) scanf("%s", raw[i]);

    int avail[C] = {0};
    for (int i = 0; i < N; ++i)
        for (int j = 0; raw[i][j]; ++j) avail[idOf(raw[i][j])]++;
    int missing = 0;
    for (int c = 0; c < C; ++c)
        if (avail[c] < need_[c]) missing += need_[c] - avail[c];
    if (missing) { printf("No %d\n", missing); return 0; }

    m = 0;
    for (int i = 0; i < N; ++i) {
        int v[C] = {0};
        for (int j = 0; raw[i][j]; ++j) {
            int c = idOf(raw[i][j]);
            if (v[c] < need_[c]) ++v[c];
        }
        int any = 0;
        for (int c = 0; c < C; ++c)
            if (v[c]) { any = 1; break; }
        if (any) {
            memcpy(cnts[m], v, sizeof v);
            lenv[m] = (int)strlen(raw[i]);
            ++m;
        }
    }
    memset(banned, 0, sizeof banned);

    for (int c = 0; c < C; ++c) {
        unitLB[c] = 1e18;
        if (!need_[c]) continue;
        for (int i = 0; i < m; ++i)
            if (cnts[i][c]) {
                double u = (double)lenv[i] / cnts[i][c];
                if (u < unitLB[c]) unitLB[c] = u;
            }
        if (unitLB[c] > 1e17) unitLB[c] = 0;
    }

    {   /* 贪心上界 */
        int ord[105];
        double key[105];
        for (int i = 0; i < m; ++i) {
            long long s = 0;
            for (int c = 0; c < C; ++c) s += cnts[i][c];
            key[i] = (double)s / lenv[i];
        }
        for (int i = 0; i < m; ++i) ord[i] = i;
        for (int x = 1; x < m; ++x) {           /* 按 key 降序插入排序 */
            int v = ord[x]; double kv = key[v];
            int y = x - 1;
            while (y >= 0 && key[ord[y]] < kv) { ord[y + 1] = ord[y]; --y; }
            ord[y + 1] = v;
        }
        char used[105] = {0};
        int cost = 0;
        memset(have_, 0, sizeof have_);
        int improved = 1;
        while (improved) {
            improved = 0;
            for (int k = 0; k < m; ++k) {
                int i = ord[k];
                if (used[i]) continue;
                int before = deficit();
                for (int c = 0; c < C; ++c) have_[c] += cnts[i][c];
                if (deficit() < before) {
                    cost += lenv[i];
                    used[i] = 1;
                    improved = 1;
                } else {
                    for (int c = 0; c < C; ++c) have_[c] -= cnts[i][c];
                }
                if (!deficit()) break;
            }
        }
        if (!deficit()) bestv = cost;
        memset(have_, 0, sizeof have_);
    }

    dfs(0);
    printf("Yes %d\n", bestv - targetLen);
    return 0;
}
