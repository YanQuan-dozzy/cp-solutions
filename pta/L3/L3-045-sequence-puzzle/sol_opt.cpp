// L3-045 序列谜题 —— 深度优化版（逻辑等价于 sol.cpp）
// ---------------------------------------------------------------------------
// 与 sol.cpp 完全相同的 DP：S[u][q] = Σ_{r: a[r]=q} Π_{c∈ch(u)} S[c][r]，
// 只做实现层的改写：
//   ① fread 全量读入 + 手写整数解析；
//   ② 子树行不再逐结点 vector<int>(n)：叶子行只有一种（= a 的入度直方图），
//      全图共用一个 slab；其余结点从带空闲链表的 slab 池取，孩子行用完立刻回收，
//      峰值内存从 O(n²) 降到 O(同时存活的行数)（链只有 2 行）；
//   ③ 单孩子结点不再走 "F 全 1 → 逐个乘" 的通用路径，直接一次散射；
//   ④ 散射保持 S[u][a[r]] += F[r] 的一趟写法（实测比「按 a 值分桶累加」快 1.3×：
//      整行 memset 是向量化的，而顺序读 F 比按桶随机 gather 便宜）；
//   ⑤ 环 / 孩子表用 CSR + 数组队列替代 vector<vector> 与 queue。
// ---------------------------------------------------------------------------
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

using namespace std;

static const int MOD = 998244353;

/* ---------------- 快读 ---------------- */
static char *ibuf;
static size_t ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = fread(ibuf, 1, 1 << 16, stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline int readInt() {
    int c = gc();
    while (c <= ' ') { if (c == -1) return -1; c = gc(); }
    int x = 0;
    while (c > ' ') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

int main() {
    ibuf = (char *)malloc(1 << 16);
    int T = readInt();
    if (T <= 0) return 0;

    vector<int> a, indeg, chCnt, chStart, chList, ord, que, vis, deg;
    vector<int> fillPos;
    vector<int> pool, slabOf, freeSlab, cycList, cycStart, cycLen;

    while (T--) {
        int n = readInt();
        if (n <= 0) break;

        a.assign(n, 0);
        indeg.assign(n, 0);
        for (int i = 0; i < n; ++i) {
            int x = readInt() - 1;
            a[i] = x;
            ++indeg[x];
        }

        /* ---- CSR 孩子表 ---- */
        chCnt.assign(n, 0);
        for (int i = 0; i < n; ++i) ++chCnt[a[i]];
        chStart.assign(n + 1, 0);
        for (int v = 0; v < n; ++v) chStart[v + 1] = chStart[v] + chCnt[v];
        chList.assign(n, 0);
        fillPos.assign(chStart.begin(), chStart.end());
        for (int i = 0; i < n; ++i) chList[fillPos[a[i]]++] = i;

        /* ---- 剥叶：数组队列（叶子先出队，保证孩子先于父亲） ---- */
        ord.clear();
        que.assign(n, 0);
        int qh = 0, qt = 0;
        deg.assign(indeg.begin(), indeg.end());
        for (int i = 0; i < n; ++i) if (deg[i] == 0) que[qt++] = i;
        while (qh < qt) {
            int u = que[qh++];
            ord.push_back(u);
            int v = a[u];
            if (--deg[v] == 0) que[qt++] = v;
        }
        const int ordLen = (int)ord.size();

        /* ---- slab 池：一行 n 个 int ---- */
        slabOf.assign(n, -1);
        pool.clear();
        freeSlab.clear();
        int nSlab = 0;
        /* 叶子共享行：S_leaf[q] = |{ r : a[r] = q }| = indeg[q] */
        const int leafSlab = nSlab++;
        pool.resize((size_t)nSlab * n);
        for (int q = 0; q < n; ++q) pool[q] = indeg[q];

        for (int oi = 0; oi < ordLen; ++oi) {
            const int u = ord[oi];
            const int st = chStart[u], en = chStart[u + 1], dc = en - st;
            if (dc == 0) { slabOf[u] = leafSlab; continue; }   /* 叶子：共用行，O(1) */

            int dst;
            if (!freeSlab.empty()) { dst = freeSlab.back(); freeSlab.pop_back(); }
            else { dst = nSlab++; pool.resize((size_t)nSlab * n); }

            int tmp = -1;
            if (dc > 1) {
                if (!freeSlab.empty()) { tmp = freeSlab.back(); freeSlab.pop_back(); }
                else { tmp = nSlab++; pool.resize((size_t)nSlab * n); }
                /* F[r] = Π_c S[c][r]（顺序访问） */
                int *F = &pool[(size_t)tmp * n];
                memcpy(F, &pool[(size_t)slabOf[chList[st]] * n], (size_t)n * sizeof(int));
                for (int ci = st + 1; ci < en; ++ci) {
                    const int *S = &pool[(size_t)slabOf[chList[ci]] * n];
                    for (int r = 0; r < n; ++r)
                        F[r] = (int)((long long)F[r] * S[r] % MOD);
                }
            }

            int *D = &pool[(size_t)dst * n];
            const int *F = &pool[(size_t)(dc > 1 ? tmp : slabOf[chList[st]]) * n];
            memset(D, 0, (size_t)n * sizeof(int));
            for (int r = 0; r < n; ++r) {
                int v = D[a[r]] + F[r];
                if (v >= MOD) v -= MOD;
                D[a[r]] = v;
            }
            if (tmp >= 0) freeSlab.push_back(tmp);

            /* 孩子行只被父亲用一次，就地回收（叶子共享行永不回收） */
            for (int ci = st; ci < en; ++ci) {
                const int s = slabOf[chList[ci]];
                if (s != leafSlab) freeSlab.push_back(s);
            }
            slabOf[u] = dst;
        }

        /* ---- 找环（数组版） ---- */
        cycList.clear();
        cycStart.clear();
        cycLen.clear();
        vis.assign(n, 0);
        for (int i = 0; i < n; ++i) {
            if (slabOf[i] != -1 || vis[i]) continue;   /* 非环节点必有 slab */
            int u = i, stc = (int)cycList.size();
            while (!vis[u]) {
                vis[u] = 1;
                cycList.push_back(u);
                u = a[u];
            }
            cycStart.push_back(stc);
            cycLen.push_back((int)cycList.size() - stc);
        }

        long long ans = 1;
        const int nc = (int)cycLen.size();
        for (int ci = 0; ci < nc; ++ci) {
            const int L = cycLen[ci];
            const int *cyc = &cycList[cycStart[ci]];
            long long W = 0;
            for (int dj = 0; dj < nc; ++dj) {
                const int M = cycLen[dj];
                if (L % M) continue;
                const int *dc = &cycList[cycStart[dj]];
                for (int base = 0; base < M; ++base) {
                    long long ways = 1;
                    int idx = base;
                    for (int j = 0; j < L; ++j) {
                        const int cj = cyc[j];
                        const int tj = dc[idx];
                        if (++idx == M) idx = 0;
                        for (int k = chStart[cj]; k < chStart[cj + 1]; ++k) {
                            const int c = chList[k];
                            const int s = slabOf[c];
                            if (s < 0) continue;             /* 环上前驱 */
                            ways = ways * pool[(size_t)s * n + tj] % MOD;
                        }
                    }
                    W += ways;
                    if (W >= MOD) W -= MOD;
                }
            }
            ans = ans * (W % MOD) % MOD;
        }

        printf("%lld\n", ans % MOD);
    }
    return 0;
}
