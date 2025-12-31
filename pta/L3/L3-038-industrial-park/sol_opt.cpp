// 工业园区建设 —— 深度优化版
//
// 逻辑与 sol.cpp 完全相同（同一套窗口枚举 + 同一套双指针最近 t 点距离和），
// 只换掉 I/O 与容器：
//   1) cin >> （每测试点 2×10^5 个字符的 string 与整数）换成 fread 全量 + 指针扫描；
//   2) cout << 逐个数字（实测占全部时间的 40%~70%）换成手写整数格式化 +
//      64 KB 行缓冲，攒满一次 fwrite；
//   3) 每个测试点的 vector 分配（one/zero/zeroPref/winSum/needQuota/useZero/useOne）
//      换成按题面上界（N ≤ 2×10^5）静态分配、按 N 清零的数组；
//   4) nearestSum 的 pref 与结果数组也改成静态，去掉每次调用的 malloc/free。
#include <cstdio>
#include <cstring>
#include <climits>

static const int MAXN = 200000 + 5;

static char ibuf[1 << 21];                      // 2 MB ≥ 题面上界（ΣN ≤ 5×10^5）

static int      onePos[MAXN], zeroPos[MAXN];
static int      zeroPref[MAXN];
static long long winSum[MAXN];
static unsigned char needQuota[MAXN];
static long long useZero[MAXN], useOne[MAXN];

static long long scanPref[MAXN];

static char obuf[1 << 16];
static size_t olen = 0;

static const char DIG2[201] =
    "00010203040506070809"
    "10111213141516171819"
    "20212223242526272829"
    "30313233343536373839"
    "40414243444546474849"
    "50515253545556575859"
    "60616263646566676869"
    "70717273747576777879"
    "80818283848586878889"
    "90919293949596979899";

static inline void oflush() {
    if (olen) { fwrite(obuf, 1, olen, stdout); olen = 0; }
}

static inline void putLL(long long x, char sep) {
    if (olen + 24 > sizeof(obuf)) oflush();
    if (x == 0) {
        obuf[olen++] = '0';
        obuf[olen++] = sep;
        return;
    }
    char tmp[24];
    int n = 0;
    unsigned long long v = (unsigned long long)x;
    while (v >= 100) {                     // 每次剥两位，除以 100 是常数除法
        const unsigned d = (unsigned)(v % 100);
        v /= 100;
        tmp[n++] = DIG2[2 * d + 1];
        tmp[n++] = DIG2[2 * d];
    }
    if (v >= 10) {
        const unsigned d = (unsigned)v;
        tmp[n++] = DIG2[2 * d + 1];
        tmp[n++] = DIG2[2 * d];
    } else {
        tmp[n++] = (char)('0' + (unsigned)v);
    }
    while (n) obuf[olen++] = tmp[--n];
    obuf[olen++] = sep;
}

static inline long long absDist(long long x, long long p) {
    return x >= p ? x - p : p - x;
}

// 每个位置 p 到最近 t 个有序点 a[0..L) 的距离和，写入 scanRes
static void nearestSum(const int* a, int L, int t, int N, long long* out) {
    scanPref[0] = 0;
    for (int i = 0; i < L; ++i) scanPref[i + 1] = scanPref[i] + a[i];

    int l = 0;        // 当前最优窗口 [l, l + t)
    int split = 0;    // 第一个满足 a[split] > p 的下标
    for (int p = 1; p <= N; ++p) {
        while (split < L && a[split] <= p) ++split;
        while (l + t < L && absDist(a[l + t], p) < absDist(a[l], p)) ++l;

        const int r = l + t;
        int mid = split;
        if (mid < l) mid = l;
        else if (mid > r) mid = r;

        const long long lp = (long long)p * (mid - l) - (scanPref[mid] - scanPref[l]);
        const long long rp = (scanPref[r] - scanPref[mid]) - (long long)p * (r - mid);
        out[p] = lp + rp;
    }
}

int main() {
    size_t len = 0, r;
    while ((r = fread(ibuf + len, 1, sizeof(ibuf) - 8 - len, stdin)) > 0) len += r;
    memset(ibuf + len, 0, 8);

    const char* p = ibuf;
    auto nextInt = [&p]() -> int {
        while (*p && (*p < '0' || *p > '9')) ++p;
        int x = 0;
        while ((unsigned)(*p - '0') <= 9u) { x = x * 10 + (*p - '0'); ++p; }
        return x;
    };

    int T = nextInt();
    while (T--) {
        const int N = nextInt(), M = nextInt(), k = nextInt();
        while (*p && (*p != '0' && *p != '1')) ++p;   // 跳过空白
        const char* s = p;
        p += N;                                        // S 是长度 N 的 0/1 串

        int nOne = 0, nZero = 0;
        zeroPref[0] = 0;
        for (int i = 1; i <= N; ++i) {
            const bool isOne = (s[i - 1] == '1');
            if (isOne) onePos[nOne++] = i;
            else zeroPos[nZero++] = i;
            zeroPref[i] = zeroPref[i - 1] + (isOne ? 0 : 1);
        }

        const int maxL = N - k + 1;
        const int half = k / 2;
        bool anyQuota = false;

        for (int pos = 1; pos <= N; ++pos) {
            int base = pos - half;
            if (base < 1) base = 1;
            else if (base > maxL) base = maxL;

            long long best = LLONG_MAX;
            int bestZeros = N + 1;

            const int l0 = (base > 1 ? base - 1 : base);
            const int l1 = (base < maxL ? base + 1 : base);
            for (int l = l0; l <= l1; ++l) {
                const int rr = l + k - 1;
                if (pos < l || pos > rr) continue;
                const long long dl = pos - l, dr = rr - pos;
                const long long sum = dl * (dl + 1) / 2 + dr * (dr + 1) / 2;
                const int zeros = zeroPref[rr] - zeroPref[l - 1];
                if (sum < best || (sum == best && zeros < bestZeros)) {
                    best = sum;
                    bestZeros = zeros;
                }
            }

            winSum[pos] = best;
            if (bestZeros > M) { needQuota[pos] = 1; anyQuota = true; }
            else needQuota[pos] = 0;
        }

        if (!anyQuota) {
            for (int pos = 1; pos <= N; ++pos) putLL(winSum[pos], pos == N ? '\n' : ' ');
            continue;
        }

        const int needOne = k - M;
        memset(useZero, 0, sizeof(long long) * (size_t)(N + 1));
        memset(useOne, 0, sizeof(long long) * (size_t)(N + 1));
        if (M > 0 && M <= nZero) nearestSum(zeroPos, nZero, M, N, useZero);
        if (needOne > 0 && needOne <= nOne) nearestSum(onePos, nOne, needOne, N, useOne);

        for (int pos = 1; pos <= N; ++pos) {
            const long long ans = needQuota[pos] ? useZero[pos] + useOne[pos] : winSum[pos];
            putLL(ans, pos == N ? '\n' : ' ');
        }
    }
    oflush();
    return 0;
}
