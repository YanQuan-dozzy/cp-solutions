// L3-016 二叉搜索树的结构 —— 深度优化版
// 与 sol.cpp 逻辑等价：fread 全量读入 + 手写整数/关键字扫描，
// 值到结点的映射用 512 槽开放寻址替代 unordered_map，
// 去掉 getline / stringstream / stoi / iostream 的全部开销。
#include <cstdio>
#include <cstring>

namespace {

constexpr int MAXN = 110;
constexpr int HASHSZ = 512;   // 2 的幂；N <= 100，负载 <= 0.2

int g_val[MAXN];
int g_lc[MAXN];
int g_rc[MAXN];
int g_par[MAXN];
int g_dep[MAXN];
int g_cnt;

int g_hk[HASHSZ];
int g_hv[HASHSZ];             // -1 表示空槽，否则为结点编号

inline void hashPut(int key, int id) {
    unsigned i = (unsigned)key & (HASHSZ - 1);
    while (g_hv[i] != -1) i = (i + 1) & (HASHSZ - 1);
    g_hk[i] = key;
    g_hv[i] = id;
}

inline int hashGet(int key) { // 找到返回编号，否则 -1
    unsigned i = (unsigned)key & (HASHSZ - 1);
    while (g_hv[i] != -1) {
        if (g_hk[i] == key) return g_hv[i];
        i = (i + 1) & (HASHSZ - 1);
    }
    return -1;
}

char g_in[1 << 16];
int g_pos, g_len;
char g_out[4096];
int g_olen;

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

// 在 g_in[s,e) 内查找 needle（不跨行）
inline bool contains(int s, int e, const char *needle, int nl) {
    for (int i = s; i + nl <= e; ++i) {
        int k = 0;
        while (k < nl && g_in[i + k] == needle[k]) ++k;
        if (k == nl) return true;
    }
    return false;
}

inline void put(const char *s, int n) {
    memcpy(g_out + g_olen, s, (size_t)n);
    g_olen += n;
}

} // namespace

int main() {
    g_len = (int)fread(g_in, 1, sizeof(g_in) - 1, stdin);
    g_pos = 0;
    g_in[g_len] = 0;

    for (int i = 0; i < HASHSZ; ++i) g_hv[i] = -1;

    int n = nextInt();
    g_cnt = 0;

    for (int i = 0; i < n; ++i) {
        int v = nextInt();
        int id = g_cnt++;
        g_val[id] = v;
        g_lc[id] = g_rc[id] = g_par[id] = -1;
        g_dep[id] = 0;
        if (id == 0) {
            hashPut(v, id);
            continue;
        }
        int cur = 0;                 // 根恒为 0 号结点
        int p = -1;
        while (cur != -1) {
            p = cur;
            if (v < g_val[cur]) {
                if (g_lc[cur] == -1) { g_lc[cur] = id; break; }
                cur = g_lc[cur];
            } else {
                if (g_rc[cur] == -1) { g_rc[cur] = id; break; }
                cur = g_rc[cur];
            }
        }
        g_par[id] = p;
        g_dep[id] = g_dep[p] + 1;
        hashPut(v, id);
    }

    int m = nextInt();
    // 跳过 M 所在行的剩余部分
    while (g_pos < g_len && g_in[g_pos] != '\n') ++g_pos;
    if (g_pos < g_len) ++g_pos;

    for (int q = 0; q < m; ++q) {
        int s = g_pos;
        while (g_pos < g_len && g_in[g_pos] != '\n') ++g_pos;
        int e = g_pos;
        if (g_pos < g_len) ++g_pos;
        if (e > s && g_in[e - 1] == '\r') --e;

        // 按空白切词，只取前两个「以数字开头」的词（与 sol.cpp 的过滤规则一致）
        int v0 = 0, v1 = 0, numCnt = 0;
        int i = s;
        while (i < e && numCnt < 2) {
            while (i < e && (g_in[i] == ' ' || g_in[i] == '\t')) ++i;
            if (i >= e) break;
            int ts = i;
            while (i < e && g_in[i] != ' ' && g_in[i] != '\t') ++i;
            int te = i;
            char c = g_in[ts];
            bool numeric = (c >= '0' && c <= '9') ||
                           (c == '-' && te - ts > 1 &&
                            g_in[ts + 1] >= '0' && g_in[ts + 1] <= '9');
            if (!numeric) continue;
            int j = ts;
            bool neg = false;
            if (g_in[j] == '-') { neg = true; ++j; }
            int x = 0;
            while (j < te && g_in[j] >= '0' && g_in[j] <= '9') {
                x = x * 10 + (g_in[j] - '0');
                ++j;
            }
            if (neg) x = -x;
            if (numCnt == 0) v0 = x;
            else v1 = x;
            ++numCnt;
        }

        bool ok = false;
        if (contains(s, e, "root", 4)) {
            if (numCnt >= 1) {
                int a = hashGet(v0);
                ok = (a != -1 && g_par[a] == -1);
            }
        } else if (contains(s, e, "siblings", 8)) {
            if (numCnt >= 2) {
                int a = hashGet(v0), b = hashGet(v1);
                if (a != -1 && b != -1) {
                    int pa = g_par[a], pb = g_par[b];
                    ok = (pa != -1 && pa == pb);
                }
            }
        } else if (contains(s, e, "parent", 6)) {
            if (numCnt >= 2) {
                int a = hashGet(v0), b = hashGet(v1);
                if (a != -1 && b != -1) ok = (g_par[b] == a);
            }
        } else if (contains(s, e, "left child", 10)) {
            if (numCnt >= 2) {
                int a = hashGet(v0), b = hashGet(v1);
                if (a != -1 && b != -1) ok = (g_lc[b] == a);
            }
        } else if (contains(s, e, "right child", 11)) {
            if (numCnt >= 2) {
                int a = hashGet(v0), b = hashGet(v1);
                if (a != -1 && b != -1) ok = (g_rc[b] == a);
            }
        } else if (contains(s, e, "same level", 10)) {
            if (numCnt >= 2) {
                int a = hashGet(v0), b = hashGet(v1);
                if (a != -1 && b != -1) ok = (g_dep[a] == g_dep[b]);
            }
        }

        put(ok ? "Yes\n" : "No\n", ok ? 4 : 3);
    }

    fwrite(g_out, 1, (size_t)g_olen, stdout);
    return 0;
}
