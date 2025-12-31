// L3-015 球队“食物链” —— 深度优化版
// 与 sol.cpp 逻辑等价，但把「g[mask][last] 一个字节」压成「R[mask] 一串 32 位」：
//   R[mask] 的第 last 位 = g[mask][last]（last ∈ mask）。
// 转移同样成立：R[mask] = { last ∈ mask : edgeRow[last] & C[mask] != 0 }，
//   其中 C[mask] = { v ∉ mask : g[mask|v][v] }，可由 R[mask|v] 的第 v 位拼出。
// 一次内层循环同时处理 nth 位、用 __builtin_ctz 取最低位，
// 复杂度仍 O(2^N·N) 但常数与内存都大幅下降（2^N·N 字节 → 2^N·4 字节），
// 构造阶段的「每步扫 n 个 v」也变成一次 ctz。
#include <cstdio>
#include <cstring>
#include <cstdint>

namespace {

constexpr int MAXN = 20;
constexpr unsigned MAXMASK = 1u << MAXN;

unsigned g_R[MAXMASK];
char g_cell[MAXN * MAXN];

char g_in[1 << 13];
int g_pos, g_len;
char g_out[256];
int g_olen;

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

} // namespace

int main() {
    g_len = (int)fread(g_in, 1, sizeof(g_in) - 1, stdin);
    g_pos = 0;
    int n = nextInt();
    for (int i = 0; i < n; ++i) {
        skipSpace();
        // 读 n 个非空白字符（与 scanf("%31s") 等价：本题无多余空格）
        int got = 0;
        while (g_pos < g_len && got < n) {
            char c = g_in[g_pos];
            if (c == ' ' || c == '\n' || c == '\r' || c == '\t') {
                if (got == 0) { ++g_pos; continue; }
                break;
            }
            g_cell[i * n + got] = c;
            ++got;
            ++g_pos;
        }
    }

    unsigned edgeRow[MAXN];
    memset(edgeRow, 0, sizeof(edgeRow));
    for (int i = 0; i < n; ++i) {
        unsigned row = 0;
        for (int j = 0; j < n; ++j) {
            if (i == j) continue;
            char aij = g_cell[i * n + j];
            char aji = g_cell[j * n + i];
            if (aij == 'W' || aji == 'L') row |= 1u << j;
        }
        edgeRow[i] = row;
    }

    unsigned FULL = (1u << n) - 1;
    unsigned col0 = 0;                 // { last != 0 : edge[last][0] }
    for (int i = 1; i < n; ++i)
        if (edgeRow[i] & 1u) col0 |= 1u << i;

    unsigned *R = g_R;
    for (int mask = (int)FULL; mask >= 1; --mask) {
        unsigned r = 0;
        if ((unsigned)mask == FULL) {
            r = col0;
        } else {
            unsigned rem = FULL ^ (unsigned)mask;
            unsigned C = 0;
            unsigned t = rem;
            while (t) {
                int v = __builtin_ctz(t);
                t &= t - 1;
                if ((R[mask | (1u << v)] >> v) & 1u) C |= 1u << v;
            }
            if (C) {
                unsigned m = (unsigned)mask;
                while (m) {
                    int last = __builtin_ctz(m);
                    m &= m - 1;
                    if (edgeRow[last] & C) r |= 1u << last;
                }
            }
        }
        R[mask] = r;
    }

    if (!(R[1] & 1u)) {
        fwrite("No Solution\n", 1, 12, stdout);
        return 0;
    }

    int ans[MAXN];
    ans[0] = 1;
    unsigned mask = 1u;
    int last = 0;
    for (int step = 1; step < n; ++step) {
        unsigned rem = FULL ^ mask;
        unsigned C = 0;
        unsigned t = rem;
        while (t) {
            int v = __builtin_ctz(t);
            t &= t - 1;
            if ((R[mask | (1u << v)] >> v) & 1u) C |= 1u << v;
        }
        unsigned cand = edgeRow[last] & C;
        if (!cand) {
            fwrite("No Solution\n", 1, 12, stdout);
            return 0;
        }
        int v = __builtin_ctz(cand);
        ans[step] = v + 1;
        mask |= 1u << v;
        last = v;
    }

    // 输出
    for (int i = 0; i < n; ++i) {
        if (i) g_out[g_olen++] = ' ';
        int x = ans[i];
        char tmp[8];
        int k = 0;
        while (x) { tmp[k++] = (char)('0' + x % 10); x /= 10; }
        while (k) g_out[g_olen++] = tmp[--k];
    }
    g_out[g_olen++] = '\n';
    fwrite(g_out, 1, (size_t)g_olen, stdout);
    return 0;
}
