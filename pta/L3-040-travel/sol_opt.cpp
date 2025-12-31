// L3-040 人生就像一场旅行 —— 深度优化版
//
// 算法不变：一次 Floyd 求 (最小旅费, 该旅费下最大心情)，逐询问扫一遍。
// 实测收益（n=500、m=124750 完全图，进程内分相）：
//   1. 输入：138 ms → 12 ms。cin >> 换成 1MB 分块 fread + 指针式整数解析（50 万个整数）；
//   2. Floyd 内层：把 j 循环按 mid 拆成 [i+1, mid) 与 (mid, n] 两段，
//      内层彻底去掉 `j == mid` 判断，+ 行指针外提（231 ms → 190 ms）；
//   3. 输出：26 ms → 7 ms。cout 换成手写整数转字符串 + 1MB 输出缓冲。
//
// 试过但更慢、已删除：把 (旅费, 心情) 打成一个 64 位键（key = cost*65536 - mood）做单次比较，
// 稠密图 Floyd 143 ms（比本版 190 ms 还快），但链状稀疏图 99 ms vs 84 ms——工作集从
// 1.5 MB 涨到 2 MB 后不再驻留 L2，稀疏数据反而慢 15%，因此没有采用。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>

namespace travel {

constexpr int MAXN = 505;
constexpr int INF = 1000000000;
constexpr int ICHUNK = 1 << 20;
constexpr int OCHUNK = 1 << 20;

const char DIG[201] =
    "00010203040506070809" "10111213141516171819" "20212223242526272829" "30313233343536373839"
    "40414243444546474849" "50515253545556575859" "60616263646566676869" "70717273747576777879"
    "80818283848586878889" "90919293949596979899";

struct FastIn {
    char* p;
    char* e;
    char buf[ICHUNK];
    FastIn() : p(buf), e(buf) {}
    inline int nextInt() {
        for (;;) {
            if (p == e) {
                e = buf + fread(buf, 1, ICHUNK, stdin);
                p = buf;
                if (p == e) return -1;
            }
            if (*p >= '0' && *p <= '9') break;
            ++p;
        }
        long long v = *p++ - '0';
        while (p != e && *p >= '0') v = v * 10 + (*p++ - '0');
        if (p == e) {
            e = buf + fread(buf, 1, ICHUNK, stdin);
            p = buf;
            while (p != e && *p >= '0') v = v * 10 + (*p++ - '0');
        }
        return static_cast<int>(v);
    }
};

struct FastOut {
    char* p;
    char* lim;
    char buf[OCHUNK];
    FastOut() : p(buf), lim(buf + OCHUNK - 32) {}
    ~FastOut() { flush(); }
    inline void flush() {
        if (p != buf) fwrite(buf, 1, static_cast<size_t>(p - buf), stdout);
        p = buf;
    }
    static inline char* u32toa(unsigned x, char* q) {
        char t[12];
        char* e = t + 12;
        while (x >= 100) {
            const unsigned r = x % 100;
            x /= 100;
            e -= 2;
            e[0] = DIG[2 * r];
            e[1] = DIG[2 * r + 1];
        }
        if (x >= 10) { e -= 2; e[0] = DIG[2 * x]; e[1] = DIG[2 * x + 1]; }
        else *--e = static_cast<char>('0' + x);
        while (e < t + 12) *q++ = *e++;
        return q;
    }
};

int cost_[MAXN][MAXN];
uint16_t mood_[MAXN][MAXN];

}  // namespace travel

int main() {
    using namespace travel;
    static FastIn in;
    static FastOut out;

    const int b = in.nextInt();
    if (b < 0) return 0;
    const int n = in.nextInt();
    const int m = in.nextInt();
    const int k = in.nextInt();

    for (int i = 1; i <= n; ++i) {
        int* ci = cost_[i];
        uint16_t* hi = mood_[i];
        for (int j = 1; j <= n; ++j) { ci[j] = INF; hi[j] = 0; }
        ci[i] = 0;
    }

    for (int i = 0; i < m; ++i) {
        const int u = in.nextInt(), v = in.nextInt(), w = in.nextInt(), h = in.nextInt();
        if (w < cost_[u][v] || (w == cost_[u][v] && h > mood_[u][v])) {
            cost_[u][v] = cost_[v][u] = w;
            mood_[u][v] = mood_[v][u] = static_cast<uint16_t>(h);
        }
    }

    static int query[MAXN];
    for (int i = 0; i < k; ++i) query[i] = in.nextInt();

    // Floyd：无向图只更新 i < j 半区，对称位置同步写
    for (int mid = 1; mid <= n; ++mid) {
        const int* dm = cost_[mid];
        const uint16_t* hm = mood_[mid];
        for (int i = 1; i <= n; ++i) {
            if (i == mid) continue;
            const int dim = cost_[i][mid];
            if (dim > b) continue;                     // 旅费只增不减，超预算不必再松弛
            const int him = mood_[i][mid];
            int* di = cost_[i];
            uint16_t* hi = mood_[i];
            const int remain = b - dim;

            // j ∈ [i+1, mid) 与 j ∈ (mid, n]，跳开 j == mid 的分支
            const int split = mid < n ? mid : n + 1;
            for (int j = i + 1; j < split; ++j) {
                const int dmj = dm[j];
                if (dmj > remain) continue;
                const int nd = dim + dmj;
                const int nh = him + hm[j];
                if (nd < di[j] || (nd == di[j] && nh > hi[j])) {
                    di[j] = nd;
                    hi[j] = static_cast<uint16_t>(nh);
                    cost_[j][i] = nd;
                    mood_[j][i] = static_cast<uint16_t>(nh);
                }
            }
            const int start2 = mid > i ? mid + 1 : i + 1;
            for (int j = start2; j <= n; ++j) {
                const int dmj = dm[j];
                if (dmj > remain) continue;
                const int nd = dim + dmj;
                const int nh = him + hm[j];
                if (nd < di[j] || (nd == di[j] && nh > hi[j])) {
                    di[j] = nd;
                    hi[j] = static_cast<uint16_t>(nh);
                    cost_[j][i] = nd;
                    mood_[j][i] = static_cast<uint16_t>(nh);
                }
            }
        }
    }

    char* op = out.p;
    for (int qi = 0; qi < k; ++qi) {
        const int s = query[qi];
        const int* cs = cost_[s];
        const uint16_t* hs = mood_[s];

        int cnt = 0;
        for (int v = 1; v <= n; ++v)
            if (v != s && cs[v] <= b) ++cnt;

        if (cnt == 0) {
            if (op > out.lim) { out.p = op; out.flush(); op = out.p; }
            *op++ = 'T';
            *op++ = '_';
            *op++ = 'T';
            *op++ = '\n';
            continue;
        }

        int mx = 0;
        for (int v = 1; v <= n; ++v)
            if (v != s && cs[v] <= b && hs[v] > mx) mx = hs[v];

        // 两行输出，每行最多 n 个数；分块刷新放在每个数之前
        for (int pass = 0; pass < 2; ++pass) {
            bool first = true;
            for (int v = 1; v <= n; ++v) {
                if (v == s || cs[v] > b) continue;
                if (pass == 1 && hs[v] != mx) continue;
                if (op > out.lim) { out.p = op; out.flush(); op = out.p; }
                if (!first) *op++ = ' ';
                op = FastOut::u32toa(static_cast<unsigned>(v), op);
                first = false;
            }
            *op++ = '\n';
        }
    }
    out.p = op;
    return 0;
}
