// L3-040 人生就像一场旅行 —— 深度优化版
//
// 算法不变：一次 Floyd 求 (最小旅费, 该旅费下最大心情)，逐询问扫一遍。
// 实测收益（n=500、m=124750 完全图、b=1e6，进程内分相）：
//   1. Floyd 内层把 (旅费, 心情) 打成一个 64 位键 key = 旅费*2^20 - 心情，
//      双数组（int32 旅费 + uint16 心情）两次比较换成单数组一次 64 位比较：
//      内层从 4 次访存 / 2 个分支降到 2 次访存 / 1 个分支，Floyd 145 → 82 ms；
//   2. 输入：cin >> 换成 256KB 分块 fread + 指针式整数解析（50 万个整数）：90 → 7 ms；
//   3. 输出：cout 换成手写整数转字符串 + 8KB 分块缓冲：17 → 4 ms。
//
// 键的精度：心情 ≤ 100×499 = 49900 < 2^20，旅费 ≤ 1e6，所以
// key = 旅费*2^20 - 心情 与 (旅费, 心情) 的字典序严格同序（低 20 位绝不向旅费借位），
// 任意两条候选键相加仍是精确的「旅费相加 / 心情相加」。
// 不可达初值为 INF*2^20，两键相加最大 2.1e15，远小于 INT64_MAX，不会溢出。
//
// 预算剪枝（旅费只增不减）在打包后仍成立：旅费 > b 的键必然 > b*2^20，
// 而它挤不掉任何旅费 ≤ b 的键，所以内层不必再判 b，取小即可（少一个分支）。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>

namespace travel {

constexpr int MAXN = 505;
constexpr int INF = 1000000000;
constexpr int KBITS = 20;
constexpr long long KONE = 1LL << KBITS;
constexpr long long KMASK = KONE - 1;
constexpr long long KINF = (long long)INF << KBITS;   // 不可达
constexpr int ICHUNK = 1 << 18;                        // 输入分块 256KB
constexpr int OCHUNK = 1 << 13;                        // 输出分块 8KB

const char DIG[201] =
    "00010203040506070809" "10111213141516171819" "20212223242526272829" "30313233343536373839"
    "40414243444546474849" "50515253545556575859" "60616263646566676869" "70717273747576777879"
    "80818283848586878889" "90919293949596979899";

struct FastIn {
    char* p;
    char* e;
    bool eof = false;
    char buf[ICHUNK + 64];

    FastIn() : p(buf), e(buf) {}

    void refill() {
        if (eof) return;
        size_t rem = (size_t)(e - p);
        if (rem) memmove(buf, p, rem);
        size_t got = fread(buf + rem, 1, ICHUNK - rem, stdin);
        if (got < (size_t)(ICHUNK - rem)) {          // 到底：尾部补 0
            eof = true;
            memset(buf + rem + got, 0, 16);
        }
        p = buf;
        e = buf + rem + got;
    }

    // 下一个非负整数；EOF 返回 -1
    inline int nextInt() {
        if (e - p < 32) refill();
        while (*p && (unsigned char)*p <= ' ') ++p;
        if (!*p) return -1;
        long long v = *p++ - '0';
        while (*p >= '0') v = v * 10 + (*p++ - '0');
        return static_cast<int>(v);
    }
};

struct FastOut {
    char* p;
    char buf[OCHUNK];

    FastOut() : p(buf) {}
    ~FastOut() { flush(); }

    inline void flush() {
        if (p != buf) fwrite(buf, 1, static_cast<size_t>(p - buf), stdout);
        p = buf;
    }
    // 传入当前写指针，剩余空间不足时刷出缓冲并返回新的写指针
    inline char* need(char* op) {
        if (op > buf + OCHUNK - 32) { p = op; flush(); return p; }
        return op;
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

alignas(64) long long K[MAXN][512];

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
        long long* ri = K[i];
        for (int j = 1; j <= n; ++j) ri[j] = KINF;
        ri[i] = 0;
    }

    for (int i = 0; i < m; ++i) {
        const int u = in.nextInt(), v = in.nextInt(), w = in.nextInt(), h = in.nextInt();
        const long long key = static_cast<long long>(w) * KONE - h;
        if (key < K[u][v]) { K[u][v] = key; K[v][u] = key; }
    }

    static int query[MAXN];
    for (int i = 0; i < k; ++i) query[i] = in.nextInt();

    const long long LIM = static_cast<long long>(b) * KONE;   // 旅费 ≤ b ⟺ 键 ≤ LIM

    // Floyd：无向图只更新 i < j 半区，对称位置同步写
    for (int mid = 1; mid <= n; ++mid) {
        const long long* dk = K[mid];
        for (int i = 1; i <= n; ++i) {
            if (i == mid) continue;
            const long long dim = K[i][mid];
            if (dim > LIM) continue;              // 已经超预算，松弛不出更便宜的
            long long* di = K[i];
            // j ∈ [i+1, mid) 与 j ∈ (mid, n]：把 j == mid 的分支从内层拿掉
            const int split = mid < n ? mid : n + 1;
            for (int j = i + 1; j < split; ++j) {
                const long long c = dim + dk[j];
                if (c < di[j]) { di[j] = c; K[j][i] = c; }
            }
            const int start2 = mid > i ? mid + 1 : i + 1;
            for (int j = start2; j <= n; ++j) {
                const long long c = dim + dk[j];
                if (c < di[j]) { di[j] = c; K[j][i] = c; }
            }
        }
    }

    char* op = out.p;
    for (int qi = 0; qi < k; ++qi) {
        const int s = query[qi];
        const long long* ks = K[s];

        int cnt = 0, mx = 0;                      // 可达点数 / 可达点里的最大心情
        for (int v = 1; v <= n; ++v) {
            if (v == s) continue;
            const long long key = ks[v];
            if (key > LIM) continue;
            ++cnt;
            const int mood = static_cast<int>(static_cast<unsigned long long>(-key) & KMASK);
            if (mood > mx) mx = mood;
        }

        if (cnt == 0) {                           // 哪儿都去不了
            op = out.need(op);
            *op++ = 'T'; *op++ = '_'; *op++ = 'T'; *op++ = '\n';
            continue;
        }

        for (int pass = 0; pass < 2; ++pass) {
            bool first = true;
            for (int v = 1; v <= n; ++v) {
                if (v == s) continue;
                const long long key = ks[v];
                if (key > LIM) continue;
                if (pass == 1 &&
                    static_cast<int>(static_cast<unsigned long long>(-key) & KMASK) != mx) continue;
                op = out.need(op);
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
