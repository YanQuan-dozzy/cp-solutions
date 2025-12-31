// 完美树 —— 树形 DP + 线性选择（深度优化版）
//
// 与 sol.cpp 逻辑等价、逐字节一致。本题基线已经是 CSR + 静态数组 + nth_element 的
// 强常数实现，可动的只剩热循环里的几处冗余，实测收益很小（见 README）：
//   1) 数字解析的内层循环由 `>= '0' && <= '9'` 两比较改成一次
//      `(unsigned)(c - '0') <= 9`；
//   2) need = ⌊(1 + odd)/2⌋ 由「子树大小减去孩子基准和」直接推出（原式
//      (s>>1) - Σ⌊sz/2⌋ 在数学上与之恒等），每个结点省掉一次累加；
//   3) 孩子循环里的「是奇数才记 delta」改成分支无关的定长写：
//      dlt[odd] 先写、odd 再按奇偶累加，只有 [0, odd) 是有效前缀；
//   4) 其余（fread 全量、CSR、nth_element 取前 hi 小、dp0/dp1 双数组）与 sol.cpp 相同。
#include <cstdio>
#include <cstring>
#include <algorithm>

static const int MAXN = 100000 + 5;
static const long long INF = (long long)4e18;

// 全部放 BSS：不 malloc、不清零（系统按需映射零页）
static char      ibuf[1 << 23];
static int       head[MAXN], kcnt[MAXN];
static int       col[MAXN], pcost[MAXN];
static int       flat[MAXN];
static int       sz[MAXN];
static int       dlt[MAXN];
static long long dp0[MAXN], dp1[MAXN];
static int       order_[MAXN], stk[MAXN];

struct Reader {
    char *p;
    inline int next() {
        while (*p && (*p < '0' || *p > '9')) ++p;
        int x = 0;
        while ((unsigned)(*p - '0') <= 9u) x = x * 10 + (*p++ - '0');
        return x;
    }
};

int main() {
    size_t len = 0;
    for (size_t r; len + 1 < sizeof(ibuf) &&
                   (r = fread(ibuf + len, 1, sizeof(ibuf) - 1 - len, stdin)) > 0; )
        len += r;
    ibuf[len] = '\0';

    Reader in{ibuf};
    const int N = in.next();
    if (N <= 0) return 0;

    for (int i = 1, ptr = 0; i <= N; ++i) {
        col[i]   = in.next();
        pcost[i] = in.next();
        const int k = in.next();
        kcnt[i] = k;
        head[i] = ptr;
        for (int j = 0; j < k; ++j) flat[ptr++] = in.next();
    }

    // 前序遍历：order_ 中父亲必在儿子之前，倒序扫描即合法后序
    int top = 0, on = 0;
    order_[on++] = 1;
    stk[top++]   = 1;
    while (top) {
        const int u = stk[--top];
        for (int i = head[u], e = head[u] + kcnt[u]; i < e; ++i) {
            const int v = flat[i];
            order_[on++] = v;
            stk[top++]   = v;
        }
    }

    for (int idx = on - 1; idx >= 0; --idx) {
        const int u = order_[idx];

        int s = 1, odd = 0;
        long long sum0 = 0;
        for (int i = head[u], e = head[u] + kcnt[u]; i < e; ++i) {
            const int v = flat[i];
            const int sv = sz[v];
            s    += sv;
            sum0 += dp0[v];
            dlt[odd] = (int)(dp1[v] - dp0[v]);   // 偶数大小的孩子不会被计入 odd 前缀
            odd += sv & 1;
        }
        sz[u] = s;

        // 需要的「多取 1」的个数 t ∈ {need-1, need, need+1}
        const long long need = (1 + odd) >> 1;   // = ⌊(1+odd)/2⌋，与 (s>>1)-Σ⌊sz/2⌋ 恒等
        long long hi = need + 1;
        if (hi > odd) hi = odd;

        // 只求 pre[hi], pre[hi-1], pre[hi-2]（pre[t] = 最小的 t 个增量之和）
        long long sHi = INF, sPrev1 = INF, sPrev2 = INF;
        if (hi >= 0) {
            if (hi < odd) std::nth_element(dlt, dlt + hi, dlt + odd);   // 期望 O(odd)
            long long S = 0, m1 = -(1LL << 62), m2 = -(1LL << 62);
            for (long long i = 0; i < hi; ++i) {        // 前 hi 小之和 + 其中最大的两个
                const long long x = dlt[i];
                S += x;
                if (x > m1) { m2 = m1; m1 = x; } else if (x > m2) m2 = x;
            }
            sHi = S;
            if (hi >= 1) sPrev1 = S - m1;               // = pre[hi-1]
            if (hi >= 2) sPrev2 = S - m1 - m2;          // = pre[hi-2]
        }
        auto pre = [&](long long t) -> long long {      // 用到的 t 必在 [hi-2, hi]
            if (t < 0 || t > odd) return INF;
            if (t == hi)     return sHi;
            if (t == hi - 1) return sPrev1;
            if (t == hi - 2) return sPrev2;
            return INF;
        };

        const long long cu0 = col[u] ? pcost[u] : 0;    // 把 u 染白的代价
        const long long cu1 = col[u] ? 0 : pcost[u];    // 把 u 染黑的代价

        // 黑点数 = base + (取 +1 的孩子数) + (u 是否为黑)
        dp0[u] = sum0 + std::min(pre(need - 1) + cu1, pre(need) + cu0);
        dp1[u] = (s & 1) ? sum0 + std::min(pre(need) + cu1, pre(need + 1) + cu0) : INF;
    }

    static char ob[32];
    const int ol = snprintf(ob, sizeof(ob), "%lld\n", std::min(dp0[1], dp1[1]));
    fwrite(ob, 1, (size_t)ol, stdout);
    return 0;
}
