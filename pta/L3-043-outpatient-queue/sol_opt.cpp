// L3-043 门诊预约排队系统 —— 深度优化版
//
// 算法不变：时间 t 从 1 推进，按「① 预约号 == t 的在等患者 → ② 80 岁及以上中预约号最小
// → ③ 其余中预约号最小」叫号；没人可叫时把 t 跳到下一位患者的到达时间。
//
// 实测收益（n = 10⁴ 最坏数据，进程内分相）：
//   1. 候诊队列：std::set<pair<int,int>> 两棵红黑树（每次插/删各一次 malloc/free）
//      换成两个按预约号的小顶堆 + served[] 惰性删除。预约号是 1..n 的排列，
//      owner[] 本身就是双射，堆里只存预约号；规则①从队列中间取人时只置位 served。
//   2. 输入：scanf("%d %d %15s %d") 换成 1MB 分块 fread + 手写解析（ID 按字节区间抄写）；
//   3. 输出：逐行 printf 换成手写整数转字符串 + 64KB 输出缓冲。
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace clinic {

constexpr int ICHUNK = 1 << 20;
constexpr int OCHUNK = 1 << 16;

// "00010203...9899"
const char DIG[201] =
    "00010203040506070809" "10111213141516171819" "20212223242526272829" "30313233343536373839"
    "40414243444546474849" "50515253545556575859" "60616263646566676869" "70717273747576777879"
    "80818283848586878889" "90919293949596979899";

struct FastIn {
    char* p;
    char* e;
    char buf[ICHUNK];
    FastIn() : p(buf), e(buf) {}
    inline void refill() { e = buf + fread(buf, 1, ICHUNK, stdin); p = buf; }
    inline int nextInt() {
        for (;;) {
            if (p == e) { refill(); if (p == e) return -1; }
            if (*p >= '0' && *p <= '9') break;
            ++p;
        }
        int v = *p++ - '0';
        while (p != e && *p >= '0') v = v * 10 + (*p++ - '0');
        if (p == e) {
            refill();
            while (p != e && *p >= '0') v = v * 10 + (*p++ - '0');
        }
        return v;
    }
    // 抄一个「非空白 token」到 dst，返回长度（ID 是 5 位数字串，含前导零）
    inline int nextToken(char* dst) {
        for (;;) {
            if (p == e) { refill(); if (p == e) { dst[0] = '\0'; return 0; } }
            if (*p > ' ') break;
            ++p;
        }
        int k = 0;
        while (p != e && *p > ' ') dst[k++] = *p++;
        if (p == e) {
            refill();
            while (p != e && *p > ' ') dst[k++] = *p++;
        }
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
    inline void ensure() { if (p > buf + OCHUNK - 32) flush(); }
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

int arr[10005];
int book[10005];
int age[10005];
char idbuf[10005][16];
int idlen[10005];
int owner[10005];
unsigned char served[10005];

int hpE[10005], szE;   // 老人候诊堆（存预约号）
int hpN[10005], szN;   // 普通候诊堆

inline void pushE(int x) {
    int k = ++szE;
    while (k > 1) {
        const int par = k >> 1;
        if (hpE[par] <= x) break;
        hpE[k] = hpE[par];
        k = par;
    }
    hpE[k] = x;
}
inline void pushN(int x) {
    int k = ++szN;
    while (k > 1) {
        const int par = k >> 1;
        if (hpN[par] <= x) break;
        hpN[k] = hpN[par];
        k = par;
    }
    hpN[k] = x;
}
inline int popE() {
    const int top = hpE[1];
    const int x = hpE[szE--];
    int k = 1;
    for (;;) {
        int c = k << 1;
        if (c > szE) break;
        if (c + 1 <= szE && hpE[c + 1] < hpE[c]) ++c;
        if (hpE[c] >= x) break;
        hpE[k] = hpE[c];
        k = c;
    }
    hpE[k] = x;
    return top;
}
inline int popN() {
    const int top = hpN[1];
    const int x = hpN[szN--];
    int k = 1;
    for (;;) {
        int c = k << 1;
        if (c > szN) break;
        if (c + 1 <= szN && hpN[c + 1] < hpN[c]) ++c;
        if (hpN[c] >= x) break;
        hpN[k] = hpN[c];
        k = c;
    }
    hpN[k] = x;
    return top;
}

}  // namespace clinic

int main() {
    using namespace clinic;
    static FastIn in;
    static FastOut out;

    const int n = in.nextInt();
    if (n < 0) return 0;

    memset(owner, 0xFF, sizeof(int) * static_cast<size_t>(n + 1));
    for (int i = 0; i < n; ++i) {
        arr[i] = in.nextInt();
        book[i] = in.nextInt();
        idlen[i] = in.nextToken(idbuf[i]);
        age[i] = in.nextInt();
        owner[book[i]] = i;
    }

    int p = 0, done = 0, t = 1;
    szE = szN = 0;

    while (done < n) {
        while (p < n && arr[p] <= t) {
            if (age[p] >= 80) pushE(book[p]);
            else pushN(book[p]);
            ++p;
        }

        int who = -1;
        if (t >= 1 && t <= n) {                    // ① 预约了当前号
            const int o = owner[t];
            if (o != -1 && !served[o] && arr[o] <= t) who = o;
        }
        if (who == -1) {                           // ② 老人中预约号最小
            while (szE > 0 && served[owner[hpE[1]]]) popE();
            if (szE > 0) who = owner[hpE[1]];
        }
        if (who == -1) {                           // ③ 普通中预约号最小
            while (szN > 0 && served[owner[hpN[1]]]) popN();
            if (szN > 0) who = owner[hpN[1]];
        }

        if (who == -1) {                           // 没人等：跳到下一位患者到达
            if (p < n) { t = arr[p]; continue; }
            break;
        }

        served[who] = 1;
        out.ensure();
        out.p = FastOut::u32toa(static_cast<unsigned>(t), out.p);
        *out.p++ = ' ';
        const char* src = idbuf[who];
        const int len = idlen[who];
        for (int k = 0; k < len; ++k) *out.p++ = src[k];
        *out.p++ = '\n';

        ++done;
        ++t;
    }
    return 0;
}
