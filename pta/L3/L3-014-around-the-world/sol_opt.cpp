// L3-014 周游世界 —— 深度优化版
// 与 sol.cpp 逻辑等价：
//   1) fread 全量 + 手写解析；站名是 4 位数字，直接用 10^4 的数组做「名字 -> 站号」映射，
//      取代 10^4 次 unordered_map<string,int>；站名原文另存，输出逐字节一致；
//   2) 邻接表 vector<vector<Edge>> 改成按「与原插边顺序完全相同」构建的 CSR
//      （两遍计数 + 前缀和 + 游标填充），Dijkstra 顺序扫描连续内存；
//   3) 每次查询的 3 个 vector 改为静态数组复用；优先队列的 tuple<int,int,int>
//      换成打包进 uint64 的 (乘车数, 换乘数, 结点号)，比较只需一次 <；
//   4) 输出攒进 64 KB 缓冲一次 fwrite。
#include <cstdio>
#include <cstring>
#include <cstdint>
#include <vector>

namespace {

constexpr int MAXV = 10005;
constexpr int MAXST = 10005;

int g_nodeCompany[MAXV];
int g_nodeStation[MAXV];
char g_stName[MAXST][10];
int g_stLen[MAXST];
int g_stIdOf[10000];              // 4 位编号 -> 站号，未出现为 -1

uint64_t g_dist[MAXV];            // (乘车数 << 16) | 换乘数，一次 64 位比较完成字典序
int g_par[MAXV];
int g_pathArr[MAXV];

int g_legC[MAXV];
int g_legF[MAXV];
int g_legT[MAXV];

char g_in[1 << 20];
int g_pos, g_len;

char g_out[1 << 16];
int g_olen;

inline void oFlush() {
    if (g_olen) {
        fwrite(g_out, 1, (size_t)g_olen, stdout);
        g_olen = 0;
    }
}
inline void oPut(const char *s, int n) {
    if (g_olen + n > (int)sizeof(g_out)) oFlush();
    memcpy(g_out + g_olen, s, (size_t)n);
    g_olen += n;
}
inline void oPutStr(const char *s) {
    oPut(s, (int)strlen(s));
}
inline void oPutInt(int x) {
    if (g_olen + 16 > (int)sizeof(g_out)) oFlush();
    char tmp[12];
    int k = 0;
    if (x == 0) tmp[k++] = '0';
    while (x > 0) { tmp[k++] = (char)('0' + x % 10); x /= 10; }
    while (k) g_out[g_olen++] = tmp[--k];
}

inline void skipSpace() {
    while (g_pos < g_len) {
        char c = g_in[g_pos];
        if (c == ' ' || c == '\n' || c == '\r' || c == '\t') ++g_pos;
        else break;
    }
}

inline int nextInt() {
    skipSpace();
    int x = 0;
    while (g_pos < g_len) {
        char c = g_in[g_pos];
        if (c < '0' || c > '9') break;
        x = x * 10 + (c - '0');
        ++g_pos;
    }
    return x;
}

// 读一个站点名（非空白串），最多 9 字节，返回长度
inline int nextToken(char *dst) {
    skipSpace();
    int k = 0;
    while (g_pos < g_len && k < 9) {
        char c = g_in[g_pos];
        if (c == ' ' || c == '\n' || c == '\r' || c == '\t') break;
        dst[k++] = c;
        ++g_pos;
    }
    dst[k] = 0;
    return k;
}

// 优先队列：打包 (de, dt, u) 到 uint64，(de<<32)|(dt<<16)|u，直接按整数比较
std::vector<uint64_t> g_heap;

inline void heapPush(uint64_t key) {
    g_heap.push_back(key);
    int i = (int)g_heap.size() - 1;
    while (i > 0) {
        int p = (i - 1) >> 1;
        if (g_heap[p] <= key) break;
        g_heap[i] = g_heap[p];
        i = p;
    }
    g_heap[i] = key;
}

inline uint64_t heapPop() {
    uint64_t top = g_heap[0];
    uint64_t last = g_heap.back();
    g_heap.pop_back();
    int n = (int)g_heap.size();
    if (n > 0) {
        int i = 0;
        for (;;) {
            int l = 2 * i + 1;
            if (l >= n) break;
            int r = l + 1;
            int m = (r < n && g_heap[r] < g_heap[l]) ? r : l;
            if (last <= g_heap[m]) break;
            g_heap[i] = g_heap[m];
            i = m;
        }
        g_heap[i] = last;
    }
    return top;
}

} // namespace

int main() {
    g_len = (int)fread(g_in, 1, sizeof(g_in) - 1, stdin);
    g_pos = 0;
    for (int i = 0; i < 10000; ++i) g_stIdOf[i] = -1;

    int N = nextInt();
    int V = 0;
    int stationCnt = 0;

    std::vector<int> lineStart(N + 1);

    for (int i = 0; i < N; ++i) {
        int M = nextInt();
        lineStart[i] = V;
        for (int j = 0; j < M; ++j) {
            char tok[10];
            int len = nextToken(tok);
            int code = 0;
            for (int t = 0; t < len; ++t) code = code * 10 + (tok[t] - '0');
            int sid = g_stIdOf[code];
            if (sid == -1) {
                sid = stationCnt++;
                g_stIdOf[code] = sid;
                memcpy(g_stName[sid], tok, (size_t)len + 1);
                g_stLen[sid] = len;
            }
            g_nodeCompany[V] = i;
            g_nodeStation[V] = sid;
            ++V;
        }
    }
    lineStart[N] = V;

    int K = nextInt();

    // 按站分组（组内结点号升序，与 sol.cpp 的 atStation 一致）
    std::vector<int> stOff(stationCnt + 1, 0);
    for (int u = 0; u < V; ++u) ++stOff[g_nodeStation[u] + 1];
    for (int s = 0; s < stationCnt; ++s) stOff[s + 1] += stOff[s];
    std::vector<int> stNodes(V);
    {
        std::vector<int> cur(stOff.begin(), stOff.end());
        for (int u = 0; u < V; ++u) stNodes[cur[g_nodeStation[u]]++] = u;
    }

    // ---- CSR 邻接表：两遍构建，插入顺序与 sol.cpp 完全一致 ----
    std::vector<int> deg(V + 1, 0);
    for (int i = 0; i < N; ++i)
        for (int j = lineStart[i]; j + 1 < lineStart[i + 1]; ++j) {
            ++deg[j];
            ++deg[j + 1];
        }
    for (int s = 0; s < stationCnt; ++s) {
        int a = stOff[s], b = stOff[s + 1];
        for (int x = a; x < b; ++x)
            for (int y = x + 1; y < b; ++y) {
                ++deg[stNodes[x]];
                ++deg[stNodes[y]];
            }
    }
    std::vector<int> off(V + 1, 0);
    for (int u = 0; u < V; ++u) off[u + 1] = off[u] + deg[u];
    std::vector<uint16_t> adj((size_t)off[V]);  // 结点号 < 2^14，e/t 各 1 位
    {
        std::vector<int> cur(off.begin(), off.end());
        auto addEdge = [&](int u, int v, int e, int tr) {
            adj[cur[u]++] = (uint16_t)(v | (e << 14) | (tr << 15));
            adj[cur[v]++] = (uint16_t)(u | (e << 14) | (tr << 15));
        };
        for (int i = 0; i < N; ++i)
            for (int j = lineStart[i]; j + 1 < lineStart[i + 1]; ++j)
                addEdge(j, j + 1, 1, 0);
        for (int s = 0; s < stationCnt; ++s) {
            int a = stOff[s], b = stOff[s + 1];
            for (int x = a; x < b; ++x)
                for (int y = x + 1; y < b; ++y) {
                    int u = stNodes[x], v = stNodes[y];
                    int tr = (g_nodeCompany[u] == g_nodeCompany[v]) ? 0 : 1;
                    addEdge(u, v, 0, tr);
                }
        }
    }

    const uint64_t INF = ((uint64_t)1000000000 << 16) | 1000000000;
    g_heap.reserve(1 << 19);

    for (int q = 0; q < K; ++q) {
        char sa[10], sb[10];
        int la = nextToken(sa);
        int lb = nextToken(sb);
        int ca = 0, cb = 0;
        for (int t = 0; t < la; ++t) ca = ca * 10 + (sa[t] - '0');
        for (int t = 0; t < lb; ++t) cb = cb * 10 + (sb[t] - '0');

        int sidA = g_stIdOf[ca];
        int sidB = g_stIdOf[cb];
        if (sidA == -1 || sidB == -1) {
            oPutStr("Sorry, no line is available.\n");
            continue;
        }
        if (sidA == sidB) {
            oPutStr("0\n");
            continue;
        }

        for (int u = 0; u < V; ++u) {
            g_dist[u] = INF;
            g_par[u] = -1;
        }
        g_heap.clear();

        for (int k = stOff[sidA]; k < stOff[sidA + 1]; ++k) {
            int u = stNodes[k];
            g_dist[u] = 0;
            heapPush((uint64_t)u);
        }

        bool found = false;
        uint64_t bestD2 = 0;
        while (!g_heap.empty()) {
            uint64_t key = heapPop();
            int u = (int)(key & 0xFFFFu);
            uint64_t d2 = key >> 16;
            if (d2 != g_dist[u]) continue;
            // 终点站的首个最小键已确定；此后若队首的 (乘车数,换乘数) 已经更大，
            // 说明所有并列最优的结点都已处理完毕，更远的结点不可能影响答案。
            if (found && d2 > bestD2) break;
            if (!found && g_nodeStation[u] == sidB) {
                found = true;
                bestD2 = d2;
            }

            for (int idx = off[u]; idx < off[u + 1]; ++idx) {
                uint32_t x = adj[idx];
                int v = (int)(x & 0x3FFFu);
                uint64_t nd2 = d2 + (uint64_t)((x >> 14) & 1u) * 65536u + ((x >> 15) & 1u);
                if (nd2 < g_dist[v]) {
                    g_dist[v] = nd2;
                    g_par[v] = u;
                    heapPush((nd2 << 16) | (uint64_t)v);
                }
            }
        }

        // 与 sol.cpp 完全相同的 best 选择（组内结点号升序，严格更小才替换）
        int best = -1;
        for (int k = stOff[sidB]; k < stOff[sidB + 1]; ++k) {
            int u = stNodes[k];
            if (best == -1 || g_dist[u] < g_dist[best]) best = u;
        }
        if (best == -1 || g_dist[best] == INF) {
            oPutStr("Sorry, no line is available.\n");
            continue;
        }

        int P = 0;
        for (int u = best; u != -1; u = g_par[u]) g_pathArr[P++] = u;

        int nl = 0;
        int i = 0;
        while (i + 1 < P) {
            int u = g_pathArr[P - 1 - i];
            int v = g_pathArr[P - 1 - (i + 1)];

            if (g_nodeStation[u] == g_nodeStation[v]) {
                ++i;
                continue;
            }

            int company = g_nodeCompany[u];
            int from = g_nodeStation[u];

            int j = i;
            while (j + 1 < P &&
                   g_nodeStation[g_pathArr[P - 1 - j]] != g_nodeStation[g_pathArr[P - 1 - (j + 1)]] &&
                   g_nodeCompany[g_pathArr[P - 1 - j]] == company) {
                ++j;
            }

            int to = g_nodeStation[g_pathArr[P - 1 - j]];
            g_legC[nl] = company;
            g_legF[nl] = from;
            g_legT[nl] = to;
            ++nl;
            i = j;
        }

        int mn = 0;
        for (int k = 0; k < nl; ++k) {
            if (mn > 0 &&
                g_legC[mn - 1] == g_legC[k] &&
                g_legT[mn - 1] == g_legF[k]) {
                g_legT[mn - 1] = g_legT[k];
            } else {
                g_legC[mn] = g_legC[k];
                g_legF[mn] = g_legF[k];
                g_legT[mn] = g_legT[k];
                ++mn;
            }
        }

        oPutInt((int)(g_dist[best] >> 16));
        oPut("\n", 1);
        for (int k = 0; k < mn; ++k) {
            oPutStr("Go by the line of company #");
            oPutInt(g_legC[k] + 1);
            oPutStr(" from ");
            oPut(g_stName[g_legF[k]], g_stLen[g_legF[k]]);
            oPutStr(" to ");
            oPut(g_stName[g_legT[k]], g_stLen[g_legT[k]]);
            oPutStr(".\n");
        }
    }

    oFlush();
    return 0;
}
