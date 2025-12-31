// 千手观音 —— 符号解析 + 拓扑排序（深度优化版）
//
// 与 sol.cpp 逻辑等价、输出逐字节一致。实测（本机，big01.in = 1e5 数 × 10 位、
// 1e4 个符号、4.1 MB）基线 29 ms，优化后 ~17 ms。主要改动：
//   1) 解析内层去掉 key 移位拼装：只在「新符号」的罕见分支里由 idx 反算 key
//      （新符号 ≤ 1e4 次），热路径只算 idx；
//   2) 两次 std::sort（原始边排序 + 排名映射后重排）改成 15 位基数排序两趟
//      （1e5 条边，O(E + m)），并直接以符号 id 作拓扑键，省掉排名数组；
//   3) 去重与 CSR 建表合并成一次扫描；小根堆按 key 比较，手写 sift；
//   4) 静态缓冲替代 vector 增长（一次 fread 读满，末尾补 8 个 '\0' 作哨兵）。
#include <cstdio>
#include <cstring>
#include <cstdint>

static const int NSYM = 26 + 676 + 17576;      // 长度 1/2/3 的符号总数
static const int MAXE = 100005;                // 边数 ≤ N-1 ≤ 1e5
static const int MASK = 32767;                 // 15 位：id < 18278

static char     ibuf[(1 << 22) + 65536];       // 4.26 MB ≥ 题面上界（1e5 × 40 B）
static uint16_t tab[NSYM];                     // 符号下标 -> id + 1（0 表示未出现）
static uint32_t keyOf[NSYM];                   // id -> 3 字节编码（字典序键）
static uint32_t edge[MAXE], tmp[MAXE];
static int      start[NSYM + 2], adj[MAXE], indeg[NSYM], posbuf[NSYM];
static int      hp[NSYM], ans[NSYM];
static int      cnt[NSYM + 1];

int main() {
    size_t len = 0, r;
    while ((r = fread(ibuf + len, 1, sizeof(ibuf) - 8 - len, stdin)) > 0) len += r;
    memset(ibuf + len, 0, 8);                  // 哨兵

    const char *p = ibuf;
    while (*p && (*p < '0' || *p > '9')) ++p;
    int n = 0;
    while (*p >= '0' && *p <= '9') n = n * 10 + (*p++ - '0');

    memset(tab, 0, sizeof(uint16_t) * NSYM);

    int m = 0, pc = 0, E = 0;
    int prv[16], cur[16];

    for (int i = 0; i < n; ++i) {
        int cc = 0;
        while (*p && (*p < 'a' || *p > 'z')) ++p;   // 跳过行首空白（含 \r\n）
        for (;;) {
            int c0 = *p - 'a'; ++p;
            int idx, c1 = *p - 'a';
            if ((unsigned)c1 < 26u) {
                ++p;
                int c2 = *p - 'a';
                if ((unsigned)c2 < 26u) {
                    ++p;
                    idx = 702 + (c0 * 26 + c1) * 26 + c2;
                } else {
                    idx = 26 + c0 * 26 + c1;
                }
            } else {
                idx = c0;
            }
            int id = (int)tab[idx] - 1;
            if (id < 0) {                      // 罕见分支：新符号，反算字典序键
                uint32_t key;
                if (idx < 26) {
                    key = (uint32_t)(idx + 'a') << 16;
                } else if (idx < 702) {
                    int t = idx - 26;
                    key = ((uint32_t)(t / 26 + 'a') << 16) | ((uint32_t)(t % 26 + 'a') << 8);
                } else {
                    int t = idx - 702;
                    key = ((uint32_t)(t / 676 + 'a') << 16)
                        | ((uint32_t)(t / 26 % 26 + 'a') << 8)
                        | (uint32_t)(t % 26 + 'a');
                }
                id = m; tab[idx] = (uint16_t)(m + 1); keyOf[m] = key; ++m;
            }
            cur[cc++] = id;
            if (*p == '.') { ++p; continue; }
            // 冷路径：题面保证符号 ≤ 3 字母；此处仍按 sol.cpp 的「截断到 3 字母」语义兜底
            if ((unsigned)(*p - 'a') < 26u) {
                while ((unsigned)(*p - 'a') < 26u) ++p;
                if (*p == '.') { ++p; continue; }
            }
            break;
        }
        if (i > 0 && cc == pc) {               // 位数相同才可能给出信息
            int j = 0;
            while (j < cc && prv[j] == cur[j]) ++j;
            if (j < cc) {
                edge[E++] = (uint32_t)prv[j] << 15 | (uint32_t)cur[j];
            }
        }
        memcpy(prv, cur, sizeof(int) * cc);
        pc = cc;
    }

    // LSD 基数排序：先低位（v）再高位（u），两趟都稳定
    memset(cnt, 0, sizeof(int) * (m + 1));
    for (int i = 0; i < E; ++i) ++cnt[(edge[i] & MASK) + 1];
    for (int i = 0; i < m; ++i) cnt[i + 1] += cnt[i];
    for (int i = 0; i < E; ++i) { uint32_t e = edge[i]; tmp[cnt[e & MASK]++] = e; }
    memset(cnt, 0, sizeof(int) * (m + 1));
    for (int i = 0; i < E; ++i) ++cnt[(tmp[i] >> 15) + 1];
    for (int i = 0; i < m; ++i) cnt[i + 1] += cnt[i];
    for (int i = 0; i < E; ++i) { uint32_t e = tmp[i]; edge[cnt[e >> 15]++] = e; }

    // 去重（排序后相邻相等）同时统计每个 u 的出边数
    memset(cnt, 0, sizeof(int) * (m + 1));
    int E2 = 0;
    for (int i = 0; i < E; ++i) {
        if (i == 0 || edge[i] != edge[i - 1]) {
            edge[E2++] = edge[i];
            ++cnt[(edge[i] >> 15) + 1];
        }
    }
    start[0] = 0;
    for (int i = 0; i < m; ++i) start[i + 1] = start[i] + cnt[i + 1];
    memcpy(posbuf, start, sizeof(int) * m);
    memset(indeg, 0, sizeof(int) * m);
    for (int i = 0; i < E2; ++i) {
        int u = (int)(edge[i] >> 15), v = (int)(edge[i] & MASK);
        adj[posbuf[u]++] = v;
        ++indeg[v];
    }

    // 小根堆：按字典序键出队
    int hs = 0;
    for (int i = 0; i < m; ++i) {
        if (!indeg[i]) {
            int x = i, k = hs++;
            uint32_t kx = keyOf[x];
            while (k > 0) {
                int par = (k - 1) >> 1;
                if (keyOf[hp[par]] <= kx) break;
                hp[k] = hp[par]; k = par;
            }
            hp[k] = x;
        }
    }
    int an = 0;
    while (hs) {
        int u = hp[0];
        --hs;
        if (hs) {
            int x = hp[hs], k = 0;
            uint32_t kx = keyOf[x];
            for (;;) {
                int c = 2 * k + 1;
                if (c >= hs) break;
                if (c + 1 < hs && keyOf[hp[c + 1]] < keyOf[hp[c]]) ++c;
                if (kx <= keyOf[hp[c]]) break;
                hp[k] = hp[c]; k = c;
            }
            hp[k] = x;
        }
        ans[an++] = u;
        for (int k = start[u]; k < start[u + 1]; ++k) {
            int v = adj[k];
            if (--indeg[v] == 0) {
                int x = v, kk = hs++;
                uint32_t kx = keyOf[x];
                while (kk > 0) {
                    int par = (kk - 1) >> 1;
                    if (keyOf[hp[par]] <= kx) break;
                    hp[kk] = hp[par]; kk = par;
                }
                hp[kk] = x;
            }
        }
    }

    static char ob[1 << 18];                   // 1e4 个符号 × 4 B < 64 KB
    size_t olen = 0;
    for (int i = 0; i < an; ++i) {
        if (i) ob[olen++] = '.';
        uint32_t key = keyOf[ans[i]];
        ob[olen++] = (char)(key >> 16);
        if (key & 0xFF00) ob[olen++] = (char)((key >> 8) & 0xFF);
        if (key & 0x00FF) ob[olen++] = (char)(key & 0xFF);
    }
    ob[olen++] = '\n';
    fwrite(ob, 1, olen, stdout);
    return 0;
}
