// 蓝桥杯 2023 国赛 研究生组 · J · 游戏的得分
// 题意：初始各 1 分，每轮胜者 ×4=2²、败者 ×2=2¹；给定模 998244353 后的分数对，
//       求得到该结果所需的最少轮次，不可达输出 -1。
//
// 思路：设一局里小蓝赢 w 次、小乔赢 l 次，共 r = w + l 轮。
//       小蓝分数 = 4^w · 2^l = 2^(2w+l)，小乔分数 = 4^l · 2^w = 2^(w+2l)。
//       记 x = 2w + l、y = w + 2l，则
//           a ≡ 2^x, b ≡ 2^y (mod p)，
//           w = (2x - y)/3，l = (2y - x)/3，r = (x + y)/3，
//       要求 w, l 非负且为整数。
//
//       先求离散对数 x ≡ A、y ≡ B (mod N)，N = ord(2)；指数不唯一，可加 N 的倍数：
//       x = A + iN，y = B + jN。按 s = i + j 从小到大枚举（r 随 s 单调增），
//       第一个满足整除与非负约束的 (x + y)/3 即为最少轮次。
//
// 关键事实：p = 998244353，p - 1 = 2^23 · 7 · 17；2 只是二次剩余，
//       ord(2) = (p-1)/2 = 2^22 · 119。不在 <2> 子群里的数（如样例的 6）直接判 -1。
//       离散对数用 Pohlig–Hellman 按 2^22、119 两段拆开求，再 CRT 合并。
// 复杂度：预处理 O(log p)；每次询问 O(log² p)（22 次平方 + 119 次查表）。
#include <bits/stdc++.h>
using namespace std;

using int64 = long long;

static constexpr int64 P = 998244353LL;

static int64 N;          // ord(2)
static int64 M2;         // N 中 2 的幂部分 2^a
static int BITS;         // a
static int REST;         // N / M2（= 119 = 7·17）
static int64 g2;         // 2^REST，阶为 M2
static vector<int64> negPow2;  // negPow2[k] = g2^{-2^k}
static vector<int64> restPow;  // restPow[j] = (2^M2)^j，j < REST
static int64 invM2modRest;

// 快速幂
static int64 modPow(int64 a, int64 e) {
    int64 r = 1;
    a %= P;
    while (e > 0) {
        if (e & 1) r = r * a % P;
        a = a * a % P;
        e >>= 1;
    }
    return r;
}

// 扩展欧几里得求 a 在模 m 下的逆元（gcd(a,m)=1）
static int64 modInverse(int64 a, int64 m) {
    int64 g = m, x = 0, x1 = 1, aa = a;
    while (aa != 0) {
        int64 q = g / aa;
        int64 tmp = g - q * aa; g = aa; aa = tmp;
        tmp = x - q * x1; x = x1; x1 = tmp;
    }
    return (x % m + m) % m;
}

// 预处理：求 ord(2)，准备 2 的幂部分与 119 部分的表
static void init() {
    int64 ord = P - 1;
    for (int64 q : {2LL, 7LL, 17LL}) {
        while (ord % q == 0 && modPow(2, ord / q) == 1) ord /= q;
    }
    N = ord;                                  // 499122176 = 2^22 · 119

    int64 t = N;
    M2 = 1; BITS = 0;
    while (t % 2 == 0) { t /= 2; M2 *= 2; BITS++; }
    REST = (int)t;                            // 119

    g2 = modPow(2, REST);                     // 阶 = M2
    int64 invG = modInverse(g2, P);
    negPow2.assign(BITS, 0);
    negPow2[0] = invG;
    for (int k = 1; k < BITS; ++k) negPow2[k] = negPow2[k - 1] * negPow2[k - 1] % P;

    int64 hRest = modPow(2, M2);              // 阶 = REST
    restPow.assign(REST, 0);
    restPow[0] = 1;
    for (int j = 1; j < REST; ++j) restPow[j] = restPow[j - 1] * hRest % P;

    invM2modRest = modInverse(M2 % REST, REST);
}

// 求 x 使 2^x ≡ a (mod P)，返回 [0, N) 内的值；a 不在 <2> 内返回 -1
static int64 dlog(int64 a) {
    // ① 2 的幂部分：t = a^REST = g2^(x mod M2)，逐位恢复二进制
    int64 t = modPow(a, REST);
    int64 x2 = 0, cur = t;
    for (int k = 0; k < BITS; ++k) {
        int64 z = cur;
        for (int j = 0; j < BITS - 1 - k; ++j) z = z * z % P;  // cur^{2^(BITS-1-k)}
        if (z != 1) {
            x2 |= 1LL << k;
            cur = cur * negPow2[k] % P;
        }
    }
    if (modPow(g2, x2) != t) return -1;       // 不在子群里

    // ② 7·17 部分：a^M2 = hRest^(x mod REST)，枚举 REST 个值查表
    int64 t2 = modPow(a, M2);
    int rRest = -1;
    for (int j = 0; j < REST; ++j) {
        if (restPow[j] == t2) { rRest = j; break; }
    }
    if (rRest < 0) return -1;

    // ③ CRT：x ≡ x2 (mod M2)，x ≡ rRest (mod REST)
    int64 u = ((rRest - x2) % REST + REST) % REST * invM2modRest % REST;
    return x2 + M2 * u;
}

// 单组询问：返回最少轮次，不可达 -1
static int64 solveOne(int64 a, int64 b) {
    int64 A = dlog(a), B = dlog(b);
    if (A < 0 || B < 0) return -1;

    // s = i + j：r 随 s 单调增，先命中即最小；比例可行域很窄，8 足够覆盖
    for (int s = 0; s <= 8; ++s) {
        if ((A + B + (int64)s * (N % 3)) % 3 != 0) continue;
        for (int i = 0; i <= s; ++i) {
            int64 x = A + (int64)i * N;
            int64 y = B + (int64)(s - i) * N;
            int64 w = 2 * x - y;
            int64 l = 2 * y - x;
            if (w % 3 == 0 && l % 3 == 0 && w >= 0 && l >= 0) {
                return (x + y) / 3;
            }
        }
    }
    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    init();

    int T;
    cin >> T;
    while (T--) {
        int64 a, b;
        cin >> a >> b;
        cout << solveOne(a, b) << '\n';
    }
    return 0;
}
