// L3-001 凑零钱 —— 深度优化版
//
// 与 sol.cpp 完全等价，收益全部来自"消掉浪费的常数"：
//   1. 一次 fread + 手写整数解析（基线里 scanf 占 65%）；
//   2. 面值 ≤ M ≤ 100，直接计数排序，替掉 std::sort；
//   3. 后缀可达性 DP 从「n 行 × (M+1) 个 char」换成「n 行 × 2 个 uint64 的位集」：
//      转移是 row[i] = row[i+1] | (row[i+1] << a[i])，一次移位或，而不是 101 次逐列赋值；
//      顺带消掉 vector<vector<char>> 的 n+1 次小分配（基线里占 15%）；
//   4. 还原时每个候选只查一位，输出走栈上缓冲 + 一次 fwrite。
// DP 的位宽只用到 [0, M]（M ≤ 100 → 2 个 64 位字），高位垃圾永不被查询，无需掩码。
#include <cstdio>
#include <cstdint>
#include <cstring>

static const int MAXN = 10000;                        // 题面 N ≤ 10^4
static char ibuf[1 << 17];
static char obuf[1 << 12];

static int cnt[128];                                  // 面值 1..M，M ≤ 100
static uint8_t a[MAXN];                               // 升序展开后的面值
static uint64_t row[(MAXN + 1) * 2];                  // 每行 2 个 64 位字（位 0..M）

static inline int readInt(const char *&p) {
    while (*p && (*p < '0' || *p > '9')) ++p;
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
        if (len + 1 >= sizeof(ibuf)) break;
    }
    ibuf[len] = '\0';

    const char *p = ibuf;
    int N = readInt(p);
    int M = readInt(p);

    memset(cnt, 0, sizeof cnt);                        // 不依赖 BSS 初值，重复调用也幂等
    for (int i = 0; i < N; ++i) {
        int v = readInt(p);
        if (v <= M) ++cnt[v];                          // 面值 > M 的硬币用不上
    }

    int n = 0;
    for (int v = 1; v <= M; ++v)
        for (int k = cnt[v]; k > 0; --k) a[n++] = (uint8_t)v;

    uint64_t *last = row + 2 * n;
    last[0] = 1;                                       // 空后缀只能凑出 0
    last[1] = 0;
    for (int i = n - 1; i >= 0; --i) {
        const uint64_t lo = last[0], hi = last[1];
        const int s = a[i];
        uint64_t *cur = last - 2;
        if (s < 64) {
            cur[0] = lo | (lo << s);
            cur[1] = hi | (hi << s) | (lo >> (64 - s));
        } else {
            cur[0] = lo;
            cur[1] = hi | (lo << (s - 64));
        }
        last = cur;
    }

    char *o = obuf;
    if (!((row[M >> 6] >> (M & 63)) & 1)) {
        memcpy(o, "No Solution\n", 12);
        o += 12;
    } else {
        int rem = M;
        for (int i = 0; i < n && rem > 0; ++i) {
            const int v = a[i];
            if (v > rem) continue;
            const int need = rem - v;
            const uint64_t *nx = row + 2 * (i + 1);
            if ((nx[need >> 6] >> (need & 63)) & 1) {
                if (v >= 100) *o++ = (char)('0' + v / 100);
                if (v >= 10) *o++ = (char)('0' + v / 10 % 10);
                *o++ = (char)('0' + v % 10);
                *o++ = ' ';
                rem = need;
            }
        }
        if (o == obuf) *o++ = '\n';
        else o[-1] = '\n';                             // 末位空格换成换行
    }
    fwrite(obuf, 1, (size_t)(o - obuf), stdout);
    return 0;
}
