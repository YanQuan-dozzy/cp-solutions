#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MOD 1000000007
#define MAXN 300005
#define MAXE 600010

static int head[MAXN], to[MAXE], nxt[MAXE], ecnt;
static int parent_[MAXN], depth_[MAXN], tin_[MAXN], sub_[MAXN];
static int order_[MAXN], childCnt[MAXN], stk_[MAXN], bit_[MAXN];
static long long fact_[MAXN];

static void addEdge(int u, int v)
{
    to[++ecnt] = v;
    nxt[ecnt] = head[u];
    head[u] = ecnt;
}

static char buf[1 << 20];
static int bufIdx = 0, bufSize = 0;

static char getChar(void)
{
    if (bufIdx >= bufSize) {
        bufSize = (int)fread(buf, 1, sizeof(buf), stdin);
        bufIdx = 0;
        if (bufSize <= 0) return 0;
    }
    return buf[bufIdx++];
}

static int nextInt(int *out)
{
    char c = getChar();
    while (c && (c < '0' || c > '9')) c = getChar();
    if (!c) return 0;
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = getChar();
    }
    *out = x;
    return 1;
}

static void bitAdd(int i, int n)
{
    for (; i <= n; i += i & -i) ++bit_[i];
}

static int bitSum(int i)
{
    int s = 0;
    for (; i > 0; i -= i & -i) s += bit_[i];
    return s;
}

int main(void)
{
    int n, r;
    if (!nextInt(&n) || !nextInt(&r)) return 0;

    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        nextInt(&u);
        nextInt(&v);
        addEdge(u, v);
        addEdge(v, u);
    }

    fact_[0] = 1;
    for (int i = 1; i <= n; ++i) fact_[i] = fact_[i - 1] * i % MOD;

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

    for (int i = 1; i <= n; ++i) sub_[i] = 1;
    for (int i = n; i > 1; --i) {
        int u = order_[i];
        sub_[parent_[u]] += sub_[u];
    }

    long long P = 1;
    for (int u = 1; u <= n; ++u) P = P * fact_[childCnt[u]] % MOD;

    long long A = 0;
    for (int u = 1; u <= n; ++u) {
        int l = tin_[u];
        int rr = l + sub_[u] - 1;
        A += bitSum(rr) - bitSum(l - 1);
        bitAdd(l, n);
    }

    long long totalPairs = 1LL * n * (n - 1) / 2;
    long long B = totalPairs - depthSum;

    const long long INV2 = (MOD + 1) / 2;
    long long ans = P * ((A % MOD + (B % MOD) * INV2 % MOD) % MOD) % MOD;

    printf("%lld\n", ans);
    return 0;
}
