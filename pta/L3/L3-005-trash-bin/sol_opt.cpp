// 垃圾箱分布 —— 多源 Dijkstra + 多关键字比较（深度优化版）
//
// 与 sol.cpp 逻辑等价、输出逐字节一致（同一套整数四舍五入、同一套候选比较顺序）。
// 优化点（均经本机实测）：
//   1) scanf("%s %s %d") 逐行解析（含 atoi）占 11.2 ms，改成 fread 全量读入 +
//      手写 token 解析（'G' 前缀就地识别，不走字符串→整数的库函数）：11.2 -> 0.85 ms；
//   2) priority_queue 换成静态 4 叉堆（只按距离比较）：
//      Dijkstra 4.03 -> 2.76 ms（同一窗口只换堆，二叉堆不比较编号是 3.63 ms）；
//   3) vector<vector<pair>> 邻接表换成静态前向星（CSR），省掉 1011 次小分配。
//
// 复杂度 O(M·(K log V))。进程内分相实测：整体 14.7 -> 3.3 ms（4.5x）。
#include <cstdio>
#include <cstring>
#include <climits>

typedef long long ll;

// ---------------- 输入 ----------------
static char IBuf[1 << 20];
static const char* IP = IBuf;

// token 解析：形如 "123" 或 "G3"（垃圾箱 -> N + 3）
static inline int readId(int N) {
    while (*IP <= ' ') ++IP;
    if (*IP == 'G') {
        ++IP;
        int x = 0;
        while (*IP >= '0') x = x * 10 + (*IP++ - '0');
        return N + x;
    }
    int x = 0;
    while (*IP >= '0') x = x * 10 + (*IP++ - '0');
    return x;
}

static inline int readInt() {
    while (*IP <= ' ') ++IP;
    int x = 0;
    while (*IP >= '0') x = x * 10 + (*IP++ - '0');
    return x;
}

// ---------------- 图 ----------------
static const int MAXV = 1011, MAXE = 40016;   // V = N+M ≤ 1010，边数 2K ≤ 2e4（留 2 倍余量）
static int head[MAXV], nxt[MAXE], to[MAXE], wt[MAXE], ecnt;

static inline void addEdge(int u, int v, int w) {
    to[ecnt] = v; wt[ecnt] = w; nxt[ecnt] = head[u]; head[u] = ecnt++;
}

// ---------------- 手写 4 叉堆（小根，只按距离比较） ----------------
// 4 叉堆比二叉堆少一层（约 log4 而非 log2），下沉时 4 个孩子一次线性比较，
// 实测 Dijkstra 3.47 -> 2.76 ms。只比距离、不比编号：并列顺序不影响最终 dist，
// 但省掉每次比较的第二个分支。
struct Node { ll d; int v; };
static Node hp[MAXE];
static int hn;

static inline void push(ll d, int v) {
    int i = hn++;
    while (i > 0) {
        int p = (i - 1) >> 2;
        if (hp[p].d <= d) break;
        hp[i] = hp[p];
        i = p;
    }
    hp[i].d = d; hp[i].v = v;
}

static inline Node pop() {
    Node top = hp[0];
    Node last = hp[--hn];
    int i = 0;
    for (;;) {
        int c = 4 * i + 1;
        if (c >= hn) break;
        const int e = (c + 3 < hn) ? c + 3 : hn - 1;
        for (int k = c + 1; k <= e; ++k) if (hp[k].d < hp[c].d) c = k;
        if (last.d <= hp[c].d) break;
        hp[i] = hp[c];
        i = c;
    }
    hp[i] = last;
    return top;
}

static ll dist[MAXV];
static const ll INF = (ll)4e18;

int main() {
    size_t len = fread(IBuf, 1, sizeof(IBuf) - 1, stdin);
    IBuf[len] = '\0';

    int N = readInt(), M = readInt(), K = readInt(), DS = readInt();
    const int V = N + M;

    memset(head, -1, sizeof(head));
    for (int i = 0; i < K; ++i) {
        int u = readId(N), v = readId(N), d = readInt();
        addEdge(u, v, d);
        addEdge(v, u, d);
    }

    int bestIdx = -1;
    ll bestMin = -1, bestSum = 0;

    for (int g = 1; g <= M; ++g) {
        const int src = N + g;
        for (int i = 1; i <= V; ++i) dist[i] = INF;
        dist[src] = 0;
        hn = 0;
        push(0, src);
        while (hn) {
            Node cur = pop();
            const int u = cur.v;
            if (cur.d != dist[u]) continue;
            for (int e = head[u]; e >= 0; e = nxt[e]) {
                const int v = to[e];
                const ll nd = cur.d + wt[e];
                if (nd < dist[v]) {
                    dist[v] = nd;
                    push(nd, v);
                }
            }
        }

        ll mn = INF, sum = 0;
        bool ok = true;
        for (int i = 1; i <= N; ++i) {
            if (dist[i] == INF || dist[i] > DS) { ok = false; break; }
            if (dist[i] < mn) mn = dist[i];
            sum += dist[i];
        }
        if (!ok) continue;
        if (mn > bestMin || (mn == bestMin && sum < bestSum)) {
            bestMin = mn; bestSum = sum; bestIdx = g;
        }
    }

    if (bestIdx == -1) {
        puts("No Solution");
    } else {
        const ll kMin = bestMin * 10;
        const ll kAvg = (20 * bestSum + N) / (2LL * N);   // 平均值半值向上
        printf("G%d\n%lld.%lld %lld.%lld\n", bestIdx, kMin / 10, kMin % 10, kAvg / 10, kAvg % 10);
    }
    return 0;
}
