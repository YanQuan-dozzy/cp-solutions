// L3-008 喊山 —— 深度优化版
//
// 与 sol.cpp 完全等价：每个询问一次 BFS（边权 1），取最远距离上编号最小的山头；
// 只能传到自己时输出 0。基线 49 ms 里 ~12 ms 是 scanf（2×10^4 个数）、~1.3 ms 才是 BFS，
// 其余约 30 ms 是本机进程启动。优化项：
//   1) fread 一次读入 + 手写整数解析：12 → 1.4 ms；
//   2) vector<vector<int>> 换 CSR（start + adj）：原本每个非空点一次 push_back 分配，
//      现在整张图 3 次分配、邻接内存连续，BFS 出边顺序扫；
//   3) 每个询问不再 vector<int> dist(n+1,-1)（O(n) 清零 + 分配），
//      改用 seen[] 时间戳 + dist[]：只有被访问过的点才写，清零开销归零；
//   4) BFS 队列换静态数组，输出攒进缓冲一次 fwrite；
//   5) 同一山头被重复询问时直接复用上次答案（k ≤ 10，最坏数据里 10 次查询全同）。
#include <cstdio>
#include <vector>
#include <cstring>

static const int MAXN = 10000;                         // 题面 n ≤ 10^4（度 ≤ 2 → m ≤ n）
static char ibuf[1 << 21];

static int seen[MAXN + 1];
static int cache[MAXN + 1];
static int dist[MAXN + 1];
static int bfsq[MAXN + 1];
static int start[MAXN + 2];
static int cur[MAXN + 2];

static inline int readInt(const char *&p) {
    while (*p < '0' || *p > '9') ++p;                  // 本题只有非负整数
    int v = 0;
    while (*p >= '0') v = v * 10 + (*p++ - '0');
    return v;
}

int main() {
    size_t len = 0;
    for (;;) {
        size_t r = fread(ibuf + len, 1, sizeof(ibuf) - 1 - len, stdin);
        if (r == 0) break;
        len += r;
    }
    ibuf[len] = '\0';

    const char *p = ibuf;
    int n = readInt(p), m = readInt(p), k = readInt(p);

    std::vector<int> eu(m), ev(m);
    memset(start, 0, sizeof(int) * (n + 2));
    for (int i = 0; i < m; ++i) {
        int a = readInt(p), b = readInt(p);
        eu[i] = a; ev[i] = b;
        ++start[a + 1];
        ++start[b + 1];
    }
    for (int v = 1; v <= n + 1; ++v) start[v] += start[v - 1];

    std::vector<int> adj(2 * m);
    memcpy(cur, start, sizeof(int) * (n + 2));
    for (int i = 0; i < m; ++i) {
        adj[cur[eu[i]]++] = ev[i];
        adj[cur[ev[i]]++] = eu[i];
    }

    static char obuf[128];
    char *o = obuf;
    for (int qi = 0; qi < k; ++qi) {
        const int s = readInt(p);
        int out = cache[s];                            // 存 答案+1，0 表示未算过
        if (out == 0) {
            const int tok = qi + 1;
            int hd = 0, tl = 0;
            bfsq[tl++] = s;
            seen[s] = tok;
            dist[s] = 0;
            int mx = 0, ans = 0;
            while (hd < tl) {
                const int u = bfsq[hd++];
                const int du = dist[u] + 1;
                for (int e = start[u]; e < start[u + 1]; ++e) {
                    const int v = adj[e];
                    if (seen[v] == tok) continue;
                    seen[v] = tok;
                    dist[v] = du;
                    bfsq[tl++] = v;
                    if (du > mx) { mx = du; ans = v; }
                    else if (du == mx && v < ans) ans = v;
                }
            }
            out = (mx == 0 ? 0 : ans) + 1;
            cache[s] = out;                            // 同一山头重复询问只做一次 BFS
        }
        const int val = out - 1;
        char tmp[8];
        int t = 0;
        int w = val;
        do { tmp[t++] = (char)('0' + w % 10); w /= 10; } while (w);
        while (t) *o++ = tmp[--t];
        *o++ = '\n';
    }
    fwrite(obuf, 1, (size_t)(o - obuf), stdout);
    return 0;
}
