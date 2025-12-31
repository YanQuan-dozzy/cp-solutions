// L3-028 森森旅游 —— 双向 Dijkstra + 懒删除小顶堆（深度优化版）
//
// 逻辑与 sol.cpp 完全等价：
//   C[i] = 1 -> i 的最少现金花费（原图，边权 c）
//   D[i] = i -> n 的最少旅游金花费（反图，边权 d）
//   cost(i) = C[i] + ceil(D[i] / a[i])，答案是 min_i cost(i)
// 每次汇率调整只重算该城市，把新值压进懒删除小顶堆，取堆顶。
//
// 优化点（均为实测有收益的项）：
//   1) fread 全量读入 + 手写无符号整数解析（原版 cin 解析 1.2e6 个数占 ~266 ms）
//   2) vector<vector<Edge>> 改 CSR（head + 邻接数组），省掉每点的 vector 头与两次堆分配
//   3) priority_queue 换手写二叉堆（16 字节条目、无 std::function、无分配）
//   4) std::set 换懒删除小顶堆（原版 1e5 次 set 插入 + 3e5 次 erase/insert 占 ~400 ms）
//   5) 输出攒进 2 MB 栈外静态缓冲，最后一次性 fwrite（原版 1e5 次 cout << 占 ~90 ms）
//   6) 全部按题面上界静态分配（n ≤ 1e5，m ≤ 2e5）
#include <cstdio>
#include <cstring>
#include <cstdlib>

typedef long long ll;
static const ll INF = (1LL << 62);

// ---------------- 静态存储 ----------------
static const int NMAX = 100000 + 2;
static const int MMAX = 200000 + 2;
static const int HMAX = 600000;          // 堆容量：Dijkstra ≤ m+n 次入堆，查询 ≤ n+q 次

static char  IN[12 << 20];
static char* pIn;

static int eu[MMAX], ev[MMAX];
static ll  ec[MMAX], ed[MMAX];
static int degF[NMAX], degR[NMAX];
static int headF[NMAX], headR[NMAX];
static int adjF[MMAX], adjR[MMAX];
static ll  wF[MMAX], wR[MMAX];
static int curF[NMAX], curR[NMAX];
static ll  a[NMAX], C[NMAX], D[NMAX], val[NMAX];

static char OUT[2 << 20];
static char* pOut;
static char* oEnd;

struct HN { ll d; int v; };
static HN heap[HMAX];
static int hn;

static inline int rd() {
    while (*pIn < '0') ++pIn;            // 输入只有非负整数，尾部 '\0' 哨兵
    int x = 0;
    do { x = x * 10 + (*pIn - '0'); } while (*++pIn >= '0');
    return x;
}

static inline void hpush(ll d, int v) {
    int i = hn++;
    while (i > 0) {
        int p = (i - 1) >> 1;
        if (heap[p].d < d || (heap[p].d == d && heap[p].v <= v)) break;
        heap[i] = heap[p];
        i = p;
    }
    heap[i].d = d;
    heap[i].v = v;
}

static inline HN hpop() {
    HN top = heap[0];
    HN last = heap[--hn];
    int i = 0;
    for (;;) {
        int l = 2 * i + 1;
        if (l >= hn) break;
        int r = l + 1;
        int s = l;
        if (r < hn && (heap[r].d < heap[l].d ||
                       (heap[r].d == heap[l].d && heap[r].v < heap[l].v))) s = r;
        if (last.d < heap[s].d || (last.d == heap[s].d && last.v <= heap[s].v)) break;
        heap[i] = heap[s];
        i = s;
    }
    heap[i] = last;
    return top;
}

static inline void putInt(ll x) {
    char t[24];
    int k = 0;
    do { t[k++] = char('0' + (int)(x % 10)); x /= 10; } while (x);
    if (pOut + k > oEnd) { fwrite(OUT, 1, (size_t)(pOut - OUT), stdout); pOut = OUT; }
    while (k) *pOut++ = t[--k];
    *pOut++ = '\n';
}

// 单源 Dijkstra：head/adj/w 为 CSR，dist 由调用方负责初始化为 INF
static void dijkstra(int src, const int* head, const int* adj, const ll* w, ll* dist) {
    dist[src] = 0;
    hn = 0;
    hpush(0, src);
    while (hn > 0) {
        HN t = hpop();
        if (t.d != dist[t.v]) continue;
        const int e = head[t.v + 1];
        for (int i = head[t.v]; i < e; ++i) {
            int v = adj[i];
            ll nd = t.d + w[i];
            if (nd < dist[v]) { dist[v] = nd; hpush(nd, v); }
        }
    }
}

int main() {
    size_t len = 0, got;
    while ((got = fread(IN + len, 1, sizeof(IN) - 64 - len, stdin)) > 0) len += got;
    memset(IN + len, 0, 64);
    pIn = IN;

    int n = rd(), m = rd(), q = rd();

    memset(degF, 0, sizeof(int) * (size_t)(n + 2));
    memset(degR, 0, sizeof(int) * (size_t)(n + 2));
    for (int i = 0; i < m; ++i) {
        int u = rd(), v = rd();
        ll c = (ll)rd(), d = (ll)rd();
        eu[i] = u; ev[i] = v; ec[i] = c; ed[i] = d;
        ++degF[u]; ++degR[v];
    }

    headF[1] = headR[1] = 0;
    for (int u = 1; u <= n; ++u) {
        headF[u + 1] = headF[u] + degF[u];
        headR[u + 1] = headR[u] + degR[u];
    }
    memcpy(curF, headF, sizeof(int) * (size_t)(n + 2));
    memcpy(curR, headR, sizeof(int) * (size_t)(n + 2));
    for (int i = 0; i < m; ++i) {
        int p = curF[eu[i]]++;
        adjF[p] = ev[i]; wF[p] = ec[i];
        int r = curR[ev[i]]++;
        adjR[r] = eu[i]; wR[r] = ed[i];
    }

    for (int i = 1; i <= n; ++i) a[i] = (ll)rd();

    for (int i = 1; i <= n; ++i) { C[i] = INF; D[i] = INF; }
    dijkstra(1, headF, adjF, wF, C);
    dijkstra(n, headR, adjR, wR, D);

    for (int i = 1; i <= n; ++i) {
        if (C[i] < INF && D[i] < INF) {
            val[i] = C[i] + (D[i] + a[i] - 1) / a[i];
            hpush(val[i], i);
        } else {
            val[i] = INF;
        }
    }

    pOut = OUT;
    oEnd = OUT + sizeof(OUT) - 32;

    for (int qi = 0; qi < q; ++qi) {
        int x = rd();
        a[x] = (ll)rd();
        if (C[x] < INF && D[x] < INF) {
            val[x] = C[x] + (D[x] + a[x] - 1) / a[x];
            hpush(val[x], x);
        } else {
            val[x] = INF;
        }
        while (heap[0].d != val[heap[0].v]) hpop();
        putInt(heap[0].d);
    }
    fwrite(OUT, 1, (size_t)(pOut - OUT), stdout);
    return 0;
}
