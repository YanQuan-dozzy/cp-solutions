// L3-022 地铁一日游（深度优化版）
//
// 与 sol.cpp 逻辑等价：Floyd 求全源最短路；对每个起点 u 按"车费 = 2 + dist/K"
// 分组，组内最大距离的点或线路端点可以出站；再做一次 bitset 传递闭包；
// 查询按编号升序输出。
//
// 优化点（均为实测有收益）：
//   1) 逐行 getline + string + nextInt 换成 fread 全量 + 指针扫描（按行尾判断线路结束）
//   2) 每点排序找"组内最远"改成一遍扫描记每组最大距离（去掉 200 次 std::sort + lambda）
//   3) Floyd 内层用三目 min + #pragma GCC ivdep 让 GCC 向量化
//   4) bitset<205> 换裸 uint64_t[4] 行，闭包用整字 OR
//   5) 输出走静态缓冲，to_string 换手写十进制
#include <cstdio>
#include <cstring>
#include <cstdint>

static const int MAXN = 204;
static const int INF = 1000000000;

static char IN[8 << 20];
static char* pIn;

static int  d[MAXN][MAXN];
static bool isEnd[MAXN];
static uint64_t R[MAXN][4];          // 每行 (N+63)/64 ≤ 4 个字
static int  hk[512], hmx[512], hst[512], ver;   // 车费分组 -> 组内最大距离（开放寻址）

static char OUT[1 << 20];
static char* pOut = OUT;

static inline int rd() {
    while (*pIn && *pIn <= ' ') ++pIn;
    int x = 0;
    do { x = x * 10 + (*pIn - '0'); } while (*++pIn >= '0');
    return x;
}

int main() {
    size_t len = 0, got;
    while ((got = fread(IN + len, 1, sizeof(IN) - 64 - len, stdin)) > 0) len += got;
    memset(IN + len, 0, 64);
    pIn = IN;

    int N = rd(), M = rd(), K = rd();

    for (int i = 0; i < N; ++i) {
        int* di = d[i];
        for (int j = 0; j < N; ++j) di[j] = INF;
        di[i] = 0;
    }

    // 每条线路：站 距离 站 距离 站 …，行尾即线路结束（空行直接跳过）
    for (int i = 0; i < M; ++i) {
        int first = rd() - 1;
        int prev = first, last = first;
        for (;;) {
            while (*pIn == ' ' || *pIn == '\t') ++pIn;
            if (*pIn == '\r') ++pIn;
            if (*pIn == '\n') { ++pIn; break; }
            if (*pIn == '\0') break;
            int w = rd();
            int cur = rd() - 1;
            if (w < d[prev][cur]) { d[prev][cur] = w; d[cur][prev] = w; }
            prev = cur;
            last = cur;
        }
        isEnd[first] = true;
        isEnd[last] = true;
    }

    // Floyd：dik + dk[j] 最大 2e9 < INT_MAX，行内无跨迭代依赖，可向量化
    for (int k = 0; k < N; ++k) {
        const int* dk = d[k];
        for (int i = 0; i < N; ++i) {
            int* di = d[i];
            int dik = di[k];
            if (dik >= INF) continue;
#pragma GCC ivdep
            for (int j = 0; j < N; ++j) {
                int v = dik + dk[j];
                di[j] = v < di[j] ? v : di[j];
            }
        }
    }

    const int W = (N + 63) >> 6;

    // 每个起点的"可出站"集合：车费相同组里的最远站 + 线路端点
    for (int u = 0; u < N; ++u) {
        ++ver;
        const int* du = d[u];
        for (int v = 0; v < N; ++v) {
            int dv = du[v];
            if (dv >= INF) continue;
            unsigned g = (unsigned)(dv / K);
            int h = (int)(g * 2654435761u) & 511;
            while (hst[h] == ver && hk[h] != (int)g) h = (h + 1) & 511;
            if (hst[h] != ver) { hst[h] = ver; hk[h] = (int)g; hmx[h] = dv; }
            else if (dv > hmx[h]) hmx[h] = dv;
        }
        uint64_t* ru = R[u];
        for (int w = 0; w < W; ++w) ru[w] = 0;
        ru[u >> 6] |= 1ULL << (u & 63);
        for (int v = 0; v < N; ++v) {
            int dv = du[v];
            if (dv >= INF) continue;
            unsigned g = (unsigned)(dv / K);
            int h = (int)(g * 2654435761u) & 511;
            while (hst[h] != ver) h = (h + 1) & 511;
            if (dv == hmx[h] || isEnd[v]) ru[v >> 6] |= 1ULL << (v & 63);
        }
    }

    // 传递闭包：reach[i] |= reach[k]（i 能到 k）
    for (int k = 0; k < N; ++k) {
        const uint64_t* rk = R[k];
        uint64_t mask = 1ULL << (k & 63);
        int kw = k >> 6;
        for (int i = 0; i < N; ++i) {
            if (!(R[i][kw] & mask)) continue;
            uint64_t* ri = R[i];
#pragma GCC ivdep
            for (int w = 0; w < W; ++w) ri[w] |= rk[w];
        }
    }

    int Q = rd();
    for (int qi = 0; qi < Q; ++qi) {
        int s = rd() - 1;
        const uint64_t* rs = R[s];
        bool first = true;
        for (int v = 0; v < N; ++v) {
            if (!((rs[v >> 6] >> (v & 63)) & 1)) continue;
            if (!first) *pOut++ = ' ';
            first = false;
            int x = v + 1;
            char t[6];
            int k = 0;
            do { t[k++] = char('0' + x % 10); x /= 10; } while (x);
            while (k) *pOut++ = t[--k];
        }
        *pOut++ = '\n';
    }
    fwrite(OUT, 1, (size_t)(pOut - OUT), stdout);
    return 0;
}
