// L3-010 是否完全二叉搜索树 —— 深度优化版
//
// 与 sol.cpp 完全等价：按“左子树键值大、右子树键值小”依次插入，
// 层序遍历时根编号 1、左孩子 2i、右孩子 2i+1，最大编号 == N 即完全二叉树。
//
// 题面 N ≤ 20，任何建树策略的绝对耗时都在微秒级，端到端由进程启动主导。
// 因此这里不做“看起来高级”的 O(N log N) 重构，只消除基线里真实存在的固定开销：
//   1) 基线的 `ios::sync_with_stdio(false)` + iostream 会带来 iostream 静态初始化，
//      N=20 时这段固定开销（约 10 ms）比算法本身大三个数量级；改用 cstdio + fread；
//   2) 递归 `insert` 换迭代：N ≤ 20 时递归深度 ≤ 20，递归本身的调用开销可以忽略，
//      但顺带省掉每个结点一次 new（20 次小分配）；
//   3) 结点存静态数组（left/right/val），层序用数组队列；
//   4) 输出直接写缓冲、一次 fwrite。
// 建树仍是 O(N·h)（N ≤ 20 时 h ≤ 20），因为要还原“按插入顺序形成的树”，
// 插序本身就是输入的一部分；降复杂度只在大 N 时才有意义，此处不适用。
#include <cstdio>

static const int MAXN = 64;                            // 题面 N ≤ 20，留余量

static int val[MAXN], lc[MAXN], rc[MAXN];
static int qn[MAXN], qi[MAXN];

static inline int readInt(const char *&p) {
    while (*p < '0' || *p > '9') ++p;
    int v = 0;
    while (*p >= '0') v = v * 10 + (*p++ - '0');
    return v;
}

int main() {
    char ibuf[4096];
    size_t len = fread(ibuf, 1, sizeof(ibuf) - 1, stdin);
    ibuf[len] = '\0';

    const char *p = ibuf;
    int n = readInt(p);

    int nodes = 1;
    val[1] = readInt(p);
    lc[1] = rc[1] = 0;
    for (int i = 1; i < n; ++i) {
        const int x = readInt(p);
        int u = 1;
        for (;;) {
            if (x > val[u]) {
                if (lc[u]) { u = lc[u]; continue; }
                lc[u] = ++nodes;
                break;
            }
            if (rc[u]) { u = rc[u]; continue; }
            rc[u] = ++nodes;
            break;
        }
        val[nodes] = x;
        lc[nodes] = rc[nodes] = 0;
    }

    int hd = 0, tl = 0, maxIndex = 0;
    qn[tl] = 1; qi[tl] = 1; ++tl;
    char obuf[512];
    char *o = obuf;
    while (hd < tl) {
        const int u = qn[hd], idx = qi[hd];
        ++hd;
        if (idx > maxIndex) maxIndex = idx;
        int v = val[u];
        char tmp[12];
        int t = 0;
        do { tmp[t++] = (char)('0' + v % 10); v /= 10; } while (v);
        while (t) *o++ = tmp[--t];
        *o++ = ' ';
        if (lc[u]) { qn[tl] = lc[u]; qi[tl] = idx * 2; ++tl; }
        if (rc[u]) { qn[tl] = rc[u]; qi[tl] = idx * 2 + 1; ++tl; }
    }
    o[-1] = '\n';                                      // 末位空格换行
    if (maxIndex == n) { *o++ = 'Y'; *o++ = 'E'; *o++ = 'S'; *o++ = '\n'; }
    else { *o++ = 'N'; *o++ = 'O'; *o++ = '\n'; }
    fwrite(obuf, 1, (size_t)(o - obuf), stdout);
    return 0;
}
