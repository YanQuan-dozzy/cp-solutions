// L3-022 地铁一日游（深度优化版）
//
// 与 sol.cpp 逻辑等价：Floyd 求全源最短路；对每个起点 u 按"车费 = 2 + dist/K"
// 分组，组内最大距离的点或线路端点可以出站；再做一次 bitset 传递闭包；
// 查询按编号升序输出。
//
// 优化点（均为实测有收益）：
//   1) 逐行 getline + string + nextInt 换成 256KB 流式 fread + 指针扫描（按行尾判断线路结束）；
//      缓冲只留 256KB（而不是一次读满整个输入），工作集驻留 L2，省掉 3MB 缓冲的缺页；
//   2) 每点排序找"组内最远"改成一遍哈希扫描记每组最大距离（去掉 200 次 std::sort + lambda）；
//   3) Floyd 内层用三目 min + #pragma GCC ivdep 让 GCC 向量化；
//   4) bitset<205> 换裸 uint64_t[4] 行，闭包用整字 OR；
//   5) 输出走 8KB 缓冲，to_string 换手写十进制。
#include <cstdio>
#include <cstring>
#include <cstdint>

static const int MAXN = 204;
static const int INF = 1000000000;

// ---------- 流式输入：一次只驻留 256KB ----------
static const int ICHUNK = 1 << 18;
static char IB[ICHUNK + 128];
static char* pIn = IB;
static char* eIn = IB;
static bool eofFlag = false;

static void refill() {
    if (eofFlag) return;
    size_t rem = (size_t)(eIn - pIn);
    if (rem) memmove(IB, pIn, rem);
    size_t want = ICHUNK - rem;
    size_t got = fread(IB + rem, 1, want, stdin);
    if (got < want) {                   // 到底：尾部补 0，解析器见到 '\0' 即停
        eofFlag = true;
        memset(IB + rem + got, 0, 16);
    }
    pIn = IB;
    eIn = IB + rem + got;
}

// 保证后续至少 64 字节可用（一个整数最多 7 位，够任何 token 读完）
static inline void need() { if (eIn - pIn < 64) refill(); }

static inline int rd() {
    need();
    while (*pIn && (unsigned char)*pIn <= ' ') ++pIn;
    if (!*pIn) return 0;
    int x = *pIn++ - '0';
    while (*pIn >= '0') x = x * 10 + (*pIn++ - '0');
    return x;
}

static int  d[MAXN][MAXN];
static bool isEnd[MAXN];
static uint64_t R[MAXN][4];          // 每行 (N+63)/64 ≤ 4 个字
static int  hk[512], hmx[512], hst[512], ver;   // 车费分组 -> 组内最大距离（开放寻址）

static char OUT[1 << 13];
static char* pOut = OUT;
static char* const OUT_END = OUT + sizeof(OUT) - 64;

int main() {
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
            need();
            char c = *pIn;
            if (c == ' ' || c == '\t' || c == '\r') { ++pIn; continue; }
            if (c == '\n') { ++pIn; break; }
            if (c == '\0') break;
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
            // 必须连 key 一起比：线性探测路上可能先撞到别的车费组的槽位
            while (hst[h] != ver || hk[h] != (int)g) h = (h + 1) & 511;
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
            if (pOut > OUT_END) { fwrite(OUT, 1, (size_t)(pOut - OUT), stdout); pOut = OUT; }
            if (!first) *pOut++ = ' ';
            first = false;
            int x = v + 1;
            char t[6];
            int k = 0;
            do { t[k++] = char('0' + x % 10); x /= 10; } while (x);
            while (k) *pOut++ = t[--k];
        }
        if (pOut > OUT_END) { fwrite(OUT, 1, (size_t)(pOut - OUT), stdout); pOut = OUT; }
        *pOut++ = '\n';
    }
    fwrite(OUT, 1, (size_t)(pOut - OUT), stdout);
    return 0;
}
