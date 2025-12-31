// L3-030 可怜的简单题 —— 深度优化版
//
// 与 sol.cpp 算法完全等价（线性筛 μ → 杜教筛求 M → 数论分块 → 批量求逆）。
// 优化点（均实测有收益，见 README）：
//   1. 全部换静态数组（BSS），省掉 vector 的堆分配与清零；
//   2. 杜教筛内层重写成「√x 分段」：l ≤ √x 逐项累加（1 次除法/项），
//      l > √x 改成按商 q 递减枚举（1 次除法/项），并用 ⌊⌊n/i⌋/l⌋ = ⌊n/(i·l)⌋
//      把 big[n/q] 换成 big[i·l]，整数除法次数降到原来的 1/3；
//   3. fread 手写解析 + 栈上缓冲输出。
#include <cstdio>
#include <cstdint>
#include <cmath>
#include <cstring>

using i64 = long long;

static constexpr int LIMIT  = 22000000;      // T 的上界（n ≤ 1e11 时不会触发）
static constexpr int BIGMAX = 100000;        // bigCnt = n/(T+1) ≈ n^(1/3) ≤ 4642
static constexpr int GMAX   = 1000000;       // 分块数 ≈ 2√n ≤ 632456

static i64 n, p, T, bigCnt;

static int8_t  mu[LIMIT + 2];
static uint8_t comp[LIMIT + 2];
static int     primes[LIMIT / 10 + 12];
static int     pref[LIMIT + 2];              // pref[i] = M(i)
static i64     big[BIGMAX];                  // big[i] = M(n / i)
static i64     qs[GMAX], prod[GMAX];

static inline i64 mulmod(i64 a, i64 b) {
    return (i64)((unsigned __int128)a * b % (unsigned __int128)p);
}

static i64 powmod(i64 a, i64 e) {
    a %= p;
    i64 r = 1 % p;
    while (e) {
        if (e & 1) r = mulmod(r, a);
        a = mulmod(a, a);
        e >>= 1;
    }
    return r;
}

static inline i64 getM(i64 x) {
    if (x <= T) return pref[(int)x];
    return big[(int)(n / x)];
}

static void build_pref() {
    mu[1] = 1;
    int np = 0;
    for (int i = 2; i <= (int)T; ++i) {
        if (!comp[i]) {
            primes[np++] = i;
            mu[i] = -1;
        }
        for (int k = 0; k < np; ++k) {
            const int pr = primes[k];
            const i64 v = (i64)i * pr;
            if (v > T) break;
            comp[(int)v] = 1;
            if (i % pr == 0) {
                mu[(int)v] = 0;
                break;
            }
            mu[(int)v] = (int8_t)(-mu[i]);
        }
    }
    int s = 0;
    pref[0] = 0;
    for (int i = 1; i <= (int)T; ++i) {
        s += mu[i];
        pref[i] = s;
    }
}

static void build_big() {
    bigCnt = n / (T + 1);                    // 所有 > T 的查询值都是 ⌊n/i⌋ 的形式
    for (i64 i = bigCnt; i >= 1; --i) {
        const i64 x = n / i;
        i64 res = 1;

        // M(x) = 1 - Σ_{l=2}^{x} M(x/l)
        i64 L = (i64)std::sqrt((long double)x);
        while ((L + 1) * (L + 1) <= x) ++L;
        while (L * L > x) --L;
        if (L < 2) L = 2;

        // 下半段 l = 2..L：每个 l 只有一项
        i64 j = i * 2;
        for (i64 l = 2; l <= L; ++l, j += i) {
            const i64 q = x / l;                             // = ⌊n/(i·l)⌋
            res -= (j <= bigCnt) ? big[(int)j] : (i64)pref[(int)q];
        }

        // 上半段：把 (L, x] 按商 q = ⌊x/l⌋ 分块，q 从 Q 递减到 1
        i64 Q = x / (L + 1);
        i64 rNext = L;                                       // ⌊x/(Q+1)⌋ ≤ L
        for (i64 q = Q; q >= 1; --q) {
            const i64 r = x / q;
            res -= (r - rNext) * (i64)pref[(int)q];
            rNext = r;
        }
        big[(int)i] = res;
    }
}

int main() {
    char ibuf[64];
    size_t len = fread(ibuf, 1, sizeof(ibuf) - 1, stdin);
    ibuf[len] = '\0';
    {
        const char *s = ibuf;
        while (*s && (*s < '0' || *s > '9')) ++s;
        n = 0;
        while (*s >= '0' && *s <= '9') n = n * 10 + (*s++ - '0');
        while (*s && (*s < '0' || *s > '9')) ++s;
        p = 0;
        while (*s >= '0' && *s <= '9') p = p * 10 + (*s++ - '0');
    }

    T = (i64)pow((long double)n, 2.0L / 3.0L);
    T = T < 1 ? 1 : T;
    T = T > n ? n : T;
    T = T > LIMIT ? LIMIT : T;

    build_pref();
    build_big();

    int G = 0;
    i64 cur = 1;
    for (i64 l = 2, r; l <= n; l = r + 1) {
        const i64 q = n / l;
        r = n / q;
        qs[G] = q;
        cur = mulmod(cur, n - q);
        prod[G] = cur;
        ++G;
    }

    // 批量求逆：一次快速幂代替 O(√n) 次
    i64 invAll = powmod(cur, p - 2);
    for (int i = G - 1; i >= 0; --i) {
        const i64 d = n - qs[i];
        const i64 prefix = (i == 0 ? 1 : prod[i - 1]);
        const i64 inv = mulmod(invAll, prefix);
        invAll = mulmod(invAll, d);
        prod[i] = inv;
    }

    i64 sum = 0;
    i64 lastM = 1;                                        // M(1)
    for (int i = 0; i < G; ++i) {
        const i64 q = qs[i];
        const i64 r = n / q;

        const i64 curM = getM(r);
        i64 coeff = (curM - lastM) % p;
        if (coeff < 0) coeff += p;
        lastM = curM;

        i64 term = mulmod(q, prod[i]);
        term = mulmod(term, coeff);
        sum += term;
        if (sum >= p) sum -= p;
    }

    i64 ans = (1 - sum) % p;
    if (ans < 0) ans += p;

    char ob[32];
    int ol = 0;
    if (ans == 0) ob[ol++] = '0';
    while (ans > 0) { ob[ol++] = (char)('0' + ans % 10); ans /= 10; }
    for (int i = 0; i < ol / 2; ++i) { char c = ob[i]; ob[i] = ob[ol - 1 - i]; ob[ol - 1 - i] = c; }
    ob[ol++] = '\n';
    fwrite(ob, 1, ol, stdout);
    return 0;
}
