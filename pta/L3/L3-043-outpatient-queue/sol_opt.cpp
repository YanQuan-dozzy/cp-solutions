// L3-043 门诊预约排队系统 —— 深度优化版
//
// 算法不变：时间 t 从 1 推进，按「① 预约号 == t 的在等患者 → ② 80 岁及以上中预约号最小
// → ③ 其余中预约号最小」叫号；没人可叫时把 t 跳到下一位患者的到达时间。
//
// 实测收益（n = 10⁴ 最坏数据，进程内分相）：
//   1. 候诊队列：std::set<pair<int,int>> 两棵红黑树（每次插/删各一次 malloc/free）
//      换成两个「预约号位图」：预约号是 1..n 的排列，插入 = 置位、叫走 = 清位，
//      取「预约号最小的在等者」= 在字数组里找第一个非零字再 __builtin_ctzll，
//      因为最小值只会单调变大，扫描指针不用回退，整体摊还 O(n/64)；
//   2. 输入：scanf("%d %d %15s %d") 换成 1MB 分块 fread + 手写解析（ID 按字节区间抄写）；
//   3. 输出：逐行 printf 换成手写整数转字符串 + 64KB 输出缓冲。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>

namespace clinic {

constexpr int ICHUNK = 1 << 20;
constexpr int OCHUNK = 1 << 16;
constexpr int MAXN = 10005;
constexpr int WMAX = (MAXN + 63) / 64;

// "00010203...9899"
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

    void refill() {                        // 保留未消费的尾巴，尾部补 0 当哨兵
        if (eof) return;
        const size_t rem = static_cast<size_t>(e - p);
        if (rem) memmove(buf, p, rem);
        const size_t want = ICHUNK - rem;
        const size_t got = fread(buf + rem, 1, want, stdin);
        if (got < want) { eof = true; memset(buf + rem + got, 0, 16); }
        p = buf;
        e = buf + rem + got;
    }
    // 保证后续至少 64 字节可读（一个整数 / 一个 5 位 ID 都远小于 64）
    inline void need() { if (e - p < 64) refill(); }

    inline int nextInt() {
        need();
        while (*p && (unsigned char)*p <= ' ') ++p;
        int v = *p++ - '0';
        while (*p >= '0') v = v * 10 + (*p++ - '0');
        return v;
    }
    // 抄一个「非空白 token」到 dst，返回长度（ID 是 5 位数字串，含前导零）
    inline int nextToken(char* dst) {
        need();
        while (*p && *p <= ' ') ++p;
        int k = 0;
        while (*p > ' ' && k < 15) dst[k++] = *p++;
        dst[k] = '\0';
        return k;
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

int arr[MAXN];
int book[MAXN];
int age[MAXN];
char idbuf[MAXN][16];
int owner[MAXN];

// 候诊位图：bit (预约号-1)。老人一个、普通一个。
uint64_t EB[WMAX], NB[WMAX];
int wE, wN;          // 「从哪个字开始找最小值」——最小值单调变大，指针只用前进

inline void insE(int b) { const int w = b >> 6; EB[w] |= 1ULL << (b & 63); if (w < wE) wE = w; }
inline void insN(int b) { const int w = b >> 6; NB[w] |= 1ULL << (b & 63); if (w < wN) wN = w; }
inline void delE(int b) { EB[b >> 6] &= ~(1ULL << (b & 63)); }
inline void delN(int b) { NB[b >> 6] &= ~(1ULL << (b & 63)); }
inline bool hasE(int b) { return (EB[b >> 6] >> (b & 63)) & 1; }
inline bool hasN(int b) { return (NB[b >> 6] >> (b & 63)) & 1; }

}  // namespace clinic

int main() {
    using namespace clinic;
    static FastIn in;
    static FastOut out;

    const int n = in.nextInt();
    if (n < 0) return 0;

    const int W = (n + 63) >> 6;
    memset(EB, 0, sizeof(uint64_t) * static_cast<size_t>(W));
    memset(NB, 0, sizeof(uint64_t) * static_cast<size_t>(W));
    memset(owner, 0xFF, sizeof(int) * static_cast<size_t>(n + 1));
    wE = wN = W;

    for (int i = 0; i < n; ++i) {
        arr[i] = in.nextInt();
        book[i] = in.nextInt() - 1;
        in.nextToken(idbuf[i]);
        age[i] = in.nextInt();
        owner[book[i]] = i;
    }

    int p = 0, done = 0, t = 1;
    char* op = out.p;

    while (done < n) {
        while (p < n && arr[p] <= t) {            // 到达时间 <= t 的全部入队
            if (age[p] >= 80) insE(book[p]);
            else insN(book[p]);
            ++p;
        }

        int who = -1;
        bool fromSet = false;
        if (t >= 1 && t <= n) {                   // ① 预约了当前号且还在等
            const int o = owner[t - 1];
            if (o != -1 && arr[o] <= t &&
                (age[o] >= 80 ? hasE(t - 1) : hasN(t - 1))) who = o;
        }
        if (who == -1) {                          // ② 老人中预约号最小
            while (wE < W && !EB[wE]) ++wE;
            if (wE < W) {
                const int b = (wE << 6) + __builtin_ctzll(EB[wE]);
                who = owner[b];
                delE(b);
                fromSet = true;
            }
        }
        if (who == -1) {                          // ③ 普通中预约号最小
            while (wN < W && !NB[wN]) ++wN;
            if (wN < W) {
                const int b = (wN << 6) + __builtin_ctzll(NB[wN]);
                who = owner[b];
                delN(b);
                fromSet = true;
            }
        }

        if (who == -1) {                          // 没人等：跳到下一位患者到达
            if (p < n) { t = arr[p]; continue; }
            break;
        }

        if (who != -1 && !fromSet) {              // 规则①从队列中间取人：清掉对应位
            const int b = book[who];
            if (age[who] >= 80) delE(b);
            else delN(b);
        }

        op = out.need(op);
        op = FastOut::u32toa(static_cast<unsigned>(t), op);
        *op++ = ' ';
        const char* src = idbuf[who];
        for (int k = 0; src[k]; ++k) *op++ = src[k];
        *op++ = '\n';

        ++done;
        ++t;
    }
    out.p = op;
    return 0;
}
