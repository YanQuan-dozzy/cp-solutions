#include <cstdio>
#include <cstring>
#include <algorithm>

using namespace std;

static const int MOD = 1000000007;
static const int MAXN = 300000 + 5;
static const int MAXE = 2 * MAXN;

int head[MAXN], to[MAXE], nxt[MAXE], ecnt;
int parent_[MAXN], depth_[MAXN], tin_[MAXN], sub_[MAXN];
int order_[MAXN], childCnt[MAXN], stk_[MAXN], bit_[MAXN];
long long fact_[MAXN];

inline void addEdge(int u, int v) {
    to[++ecnt] = v;
    nxt[ecnt] = head[u];
    head[u] = ecnt;
}

struct FastScanner {
    static const int BUFSIZE = 1 << 20;
    char buf[BUFSIZE];
    int idx = 0, size = 0;

    inline char getChar() {
        if (idx >= size) {
            size = (int)fread(buf, 1, BUFSIZE, stdin);
            idx = 0;
            if (size == 0) return 0;
        }
        return buf[idx++];
    }

    template <class T>
    bool nextInt(T &out) {
        char c = getChar();
        while (c && (c < '0' || c > '9')) c = getChar();
        if (!c) return false;
        T x = 0;
        while (c >= '0' && c <= '9') {
            x = x * 10 + (c - '0');
            c = getChar();
        }
        out = x;
        return true;
    }
};

inline void bitAdd(int i, int n) {
    for (; i <= n; i += i & -i) ++bit_[i];
}

inline int bitSum(int i) {
    int s = 0;
    for (; i > 0; i -= i & -i) s += bit_[i];
    return s;
}

int main() {
    FastScanner in;
    int n, r;
    if (!in.nextInt(n) || !in.nextInt(r)) return 0;

    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        in.nextInt(u);
        in.nextInt(v);
        addEdge(u, v);
        addEdge(v, u);
    }

    // 阶乘
    fact_[0] = 1;
    for (int i = 1; i <= n; ++i) {
        fact_[i] = fact_[i - 1] * i % MOD;
    }

    // 迭代 DFS：求父节点、深度、preorder、子树大小、子节点数量
    int top = 0;
    stk_[top++] = r;
    parent_[r] = 0;

    int timer = 0;
    long long depthSum = 0;

    while (top) {
        int u = stk_[--top];
        tin_[u] = ++timer;
        order_[timer] = u;

        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v == parent_[u]) continue;

            parent_[v] = u;
            depth_[v] = depth_[u] + 1;
            depthSum += depth_[v];
            ++childCnt[u];
            stk_[top++] = v;
        }
    }

    // 逆序累加得到子树大小
    for (int i = 1; i <= n; ++i) sub_[i] = 1;
    for (int i = n; i > 1; --i) {
        int u = order_[i];
        sub_[parent_[u]] += sub_[u];
    }

    // P = 所有节点子节点数的阶乘之积
    long long P = 1;
    for (int u = 1; u <= n; ++u) {
        P = P * fact_[childCnt[u]] % MOD;
    }

    // A：祖先编号 > 后代编号 的点对数
    // 按编号从小到大处理；树状数组中只有编号更小的节点。
    // 查询 u 的子树中有多少个这样节点，即为以 u 为祖先的贡献。
    long long A = 0;
    for (int u = 1; u <= n; ++u) {
        int l = tin_[u];
        int rr = l + sub_[u] - 1;
        A += bitSum(rr) - bitSum(l - 1);
        bitAdd(l, n);
    }

    long long totalPairs = 1LL * n * (n - 1) / 2;
    long long B = totalPairs - depthSum; // 互不为祖先的点对数

    const long long INV2 = (MOD + 1) / 2;
    long long ans = P * ((A % MOD + (B % MOD) * INV2 % MOD) % MOD) % MOD;

    printf("%lld\n", ans);
    return 0;
}
