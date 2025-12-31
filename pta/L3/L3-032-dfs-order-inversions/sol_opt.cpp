// 所有 DFS 序的逆序对之和 —— 深度优化版
//
// 与 sol.cpp 逻辑等价、逐字节一致。思路不变（P · (A + B/2)），只压常数：
//   1) 解析：FastScanner 的逐字符 getChar（每字符一次缓冲区越界判断）换成
//      全量 fread + 指针扫描；
//   2) DFS：前向星（nxt 链随机跳转）换成 CSR，邻接遍历变成连续内存；
//   3) childCnt 不统计：树里 childCnt[u] = deg[u] - (u != r)，且阶乘只需算到
//      max childCnt（大多数结点度为 1/2），P 也只在 childCnt ≥ 2 的点上乘；
//   4) A 的统计按子树大小分流：sub ≤ 32 时直接扫 preorder 区间
//      （order_[x] < u 就是「编号更小」），顺序访问；大子树仍走树状数组。
//      全部子树都不超过 32 时连树状数组的插入也省掉；
//   5) 静态数组、无 vector、无递归。
#include <cstdio>
#include <cstring>

static const int MOD = 1000000007;
static const int MAXN = 300000 + 5;
static const int MAXE = 2 * MAXN;
static const int SMALL = 32;                   // preorder 直扫的子树大小上限

static char ibuf[(1 << 22) + (1 << 20)];

static int eu[MAXN], ev[MAXN];
static int deg[MAXN], start[MAXN], adj[MAXE];
static int parent_[MAXN], tin_[MAXN], sub_[MAXN];
static int order_[MAXN], stk_[MAXN], bit_[MAXN], pos_[MAXN];
static long long fact_[MAXN];

int main() {
    size_t len = 0, rr_;
    while ((rr_ = fread(ibuf + len, 1, sizeof(ibuf) - 8 - len, stdin)) > 0) len += rr_;
    memset(ibuf + len, 0, 8);

    const char *p = ibuf;
    auto nextInt = [&p]() -> int {
        while (*p && *p < '0') ++p;
        int x = 0;
        while (*p >= '0') { x = x * 10 + (*p - '0'); ++p; }
        return x;
    };

    int n = nextInt();
    int r = nextInt();
    if (n <= 1) { if (n == 1) printf("0\n"); return 0; }

    memset(deg, 0, sizeof(int) * (n + 2));
    for (int i = 0; i < n - 1; ++i) {
        int u = nextInt(), v = nextInt();
        eu[i] = u; ev[i] = v;
        ++deg[u]; ++deg[v];
    }

    // CSR：start[u] 是 u 的邻接起始下标
    start[1] = 0;
    for (int u = 1; u <= n; ++u) start[u + 1] = start[u] + deg[u];
    memcpy(pos_ + 1, start + 1, sizeof(int) * n);
    for (int i = 0; i < n - 1; ++i) {
        int u = eu[i], v = ev[i];
        adj[pos_[u]++] = v;
        adj[pos_[v]++] = u;
    }

    // 阶乘只需到 max childCnt
    int maxc = 0;
    for (int u = 1; u <= n; ++u) {
        int c = deg[u] - (u != r);
        if (c > maxc) maxc = c;
    }
    fact_[0] = 1;
    for (int i = 1; i <= maxc; ++i) fact_[i] = fact_[i - 1] * i % MOD;

    // 迭代 DFS：preorder / tin / parent
    int top = 0, timer = 0;
    stk_[top++] = r;
    parent_[r] = 0;
    while (top) {
        int u = stk_[--top];
        order_[++timer] = u;
        tin_[u] = timer;
        const int pu = parent_[u];
        for (int k = start[u], kend = start[u + 1]; k < kend; ++k) {
            int v = adj[k];
            if (v == pu) continue;
            parent_[v] = u;
            stk_[top++] = v;
        }
    }

    // 逆序累加得到子树大小；顺带得到 Σ depth = Σ (sub - 1)
    for (int i = 1; i <= n; ++i) sub_[i] = 1;
    for (int i = n; i > 1; --i) {
        int u = order_[i];
        sub_[parent_[u]] += sub_[u];
    }
    long long depthSum = -n;
    for (int u = 1; u <= n; ++u) depthSum += sub_[u];

    // P = ∏ childCnt!（childCnt < 2 时为 1，跳过）
    long long P = 1;
    for (int u = 1; u <= n; ++u) {
        int c = deg[u] - (u != r);
        if (c >= 2) P = P * fact_[c] % MOD;
    }

    // A：编号小的点（已插入）落在子树区间里的个数
    //   sub ≤ SMALL：子树区间短，直接扫 preorder（顺序内存）比树状数组快得多
    //   大子树的总长度若也不大（如菊花图），干脆全直扫，连树状数组都不建
    long long scanCost = 0;
    for (int u = 1; u <= n; ++u) {
        if (sub_[u] > SMALL) scanCost += sub_[u];
    }
    const bool useBit = scanCost > 4LL * n;
    long long A = 0;
    for (int u = 1; u <= n; ++u) {
        const int l = tin_[u];
        const int sz = sub_[u];
        if (!useBit || sz <= SMALL) {
            const int *q = order_ + l;
            int c = 0;
            for (int k = 0; k < sz; ++k) c += (q[k] < u);
            A += c;
        } else {
            int i = l + sz - 1, s = 0;
            for (; i > 0; i -= i & -i) s += bit_[i];
            for (i = l - 1; i > 0; i -= i & -i) s -= bit_[i];
            A += s;
        }
        if (useBit) {
            for (int i = l; i <= n; i += i & -i) ++bit_[i];
        }
    }

    const long long totalPairs = 1LL * n * (n - 1) / 2;
    const long long B = totalPairs - depthSum;
    const long long INV2 = (MOD + 1) / 2;
    const long long ans = P * ((A % MOD + (B % MOD) * INV2 % MOD) % MOD) % MOD;

    static char ob[32];
    int ol = snprintf(ob, sizeof(ob), "%lld\n", ans);
    fwrite(ob, 1, (size_t)ol, stdout);
    return 0;
}
