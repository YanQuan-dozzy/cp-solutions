// L3-018 森森美图 —— 深度优化版
// 与 sol.cpp 逻辑等价：
//   1) fread 全量读入 + 手写整数解析（分值本就是 0..1000 的整数，转 double 精确）；
//   2) 直线 AB 的侧别（叉积符号）预处理成每格一个 int8，Dijkstra 里零叉积计算；
//   3) 网格加一圈哨兵边，热循环去掉四向越界判断，索引退化成 8 个常量偏移；
//   4) 扁平数组 + 手写二叉堆替代 vector<vector<double>> 与嵌套 pair 的 priority_queue。
#include <cstdio>
#include <cstring>
#include <cmath>
#include <vector>
#include <algorithm>

namespace {

constexpr int MAXWD = 102;          // M <= 100，加两列哨兵
constexpr int MAXCELL = MAXWD * MAXWD + 8;

double g_w[MAXCELL];                // 每格分值（double，与 sol.cpp 同类型）
signed char g_side[MAXCELL];        // 叉积符号：+1 / -1 / 0（含哨兵）
double g_dist[MAXCELL];

const double INF = 1e100;

struct HNode {
    double d;
    int u;
};

std::vector<HNode> g_heap;

inline void heapPush(double d, int u) {
    g_heap.push_back({d, u});
    int i = (int)g_heap.size() - 1;
    while (i > 0) {
        int p = (i - 1) >> 1;
        if (g_heap[p].d <= g_heap[i].d) break;
        HNode t = g_heap[p];
        g_heap[p] = g_heap[i];
        g_heap[i] = t;
        i = p;
    }
}

inline HNode heapPop() {
    HNode top = g_heap[0];
    HNode last = g_heap.back();
    g_heap.pop_back();
    int n = (int)g_heap.size();
    if (n > 0) {
        g_heap[0] = last;
        int i = 0;
        for (;;) {
            int l = 2 * i + 1;
            if (l >= n) break;
            int r = l + 1;
            int m = (r < n && g_heap[r].d < g_heap[l].d) ? r : l;
            if (g_heap[i].d <= g_heap[m].d) break;
            HNode t = g_heap[i];
            g_heap[i] = g_heap[m];
            g_heap[m] = t;
            i = m;
        }
    }
    return top;
}

char g_in[1 << 20];
int g_pos, g_len;

inline int nextInt() {
    while (g_pos < g_len) {
        char c = g_in[g_pos];
        if (c == ' ' || c == '\n' || c == '\r' || c == '\t') ++g_pos;
        else break;
    }
    int sign = 1;
    if (g_in[g_pos] == '-') { sign = -1; ++g_pos; }
    int x = 0;
    while (g_pos < g_len) {
        char c = g_in[g_pos];
        if (c < '0' || c > '9') break;
        x = x * 10 + (c - '0');
        ++g_pos;
    }
    return sign * x;
}

} // namespace

int main() {
    g_len = (int)fread(g_in, 1, sizeof(g_in) - 1, stdin);
    g_pos = 0;

    int N = nextInt();
    int M = nextInt();
    int Wd = M + 2;
    int total = (N + 2) * Wd;

    for (int i = 0; i < total; ++i) {
        g_w[i] = 0.0;
        g_side[i] = 0;
    }

    for (int y = 0; y < N; ++y) {
        int base = (y + 1) * Wd + 1;
        for (int x = 0; x < M; ++x) {
            g_w[base + x] = (double)nextInt();
        }
    }

    int x1 = nextInt(), y1 = nextInt(), x2 = nextInt(), y2 = nextInt();

    // 预处理侧别（叉积符号）
    long long vx = x2 - x1;
    long long vy = y2 - y1;
    for (int y = 0; y < N; ++y) {
        int base = (y + 1) * Wd + 1;
        long long wy = y - y1;
        for (int x = 0; x < M; ++x) {
            long long wx = x - x1;
            long long cr = vx * wy - vy * wx;
            g_side[base + x] = (cr > 0) ? 1 : ((cr < 0) ? -1 : 0);
        }
    }

    const double SQRT2M1 = std::sqrt(2.0) - 1.0;
    const int startIdx = (y1 + 1) * Wd + (x1 + 1);
    const int endIdx = (y2 + 1) * Wd + (x2 + 1);

    // 8 邻居偏移；k >= 4 为斜向
    const int off[8] = {1, -1, Wd, -Wd, Wd + 1, -Wd + 1, Wd - 1, -Wd - 1};

    g_heap.reserve(1 << 17);

    auto dijkstra = [&](int side) -> double {
        std::fill(g_dist, g_dist + total, INF);
        g_heap.clear();

        double ds = g_w[startIdx];
        g_dist[startIdx] = ds;
        heapPush(ds, startIdx);

        while (!g_heap.empty()) {
            HNode top = heapPop();
            int u = top.u;
            if (top.d != g_dist[u]) continue;
            double du = top.d;
            double wu = g_w[u];

            for (int k = 0; k < 8; ++k) {
                int v = u + off[k];
                if (v != endIdx && g_side[v] != side) continue;

                double wv = g_w[v];
                double nd = du + wv;
                if (k >= 4) nd += (wu + wv) * SQRT2M1;

                if (nd < g_dist[v]) {
                    g_dist[v] = nd;
                    heapPush(nd, v);
                }
            }
        }
        return g_dist[endIdx];
    };

    double d1 = dijkstra(1);
    double d2 = dijkstra(-1);
    double ans = d1 + d2 - g_w[startIdx] - g_w[endIdx];

    char out[512];              // INF（1e100）的定点表示有 101 位整数
    int n = snprintf(out, sizeof(out), "%.2f\n", ans);
    if (n >= (int)sizeof(out)) n = (int)sizeof(out) - 1;
    fwrite(out, 1, (size_t)n, stdout);
    return 0;
}
