#include <bits/stdc++.h>
using namespace std;

using i64 = long long;
using i128 = __int128_t;

static i64 n, p, T, bigCnt;
static vector<int> pref;          // pref[i] = M(i), i <= T
static vector<i64> big;           // big[i] = M(n / i), n / i > T
static constexpr i64 LIMIT = 22000000;

static inline i64 mulmod(i64 a, i64 b) {
    return (i64)((i128)a * b % p);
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
    // 线性筛 mu
    vector<int8_t> mu(T + 1, 0);
    mu[1] = 1;
    {
        vector<bool> comp(T + 1, false);   // 位压缩，节省内存
        vector<int> primes;
        primes.reserve(T / 15 + 10);

        for (int i = 2; i <= (int)T; ++i) {
            if (!comp[i]) {
                primes.push_back(i);
                mu[i] = -1;
            }
            for (int pr : primes) {
                i64 v = 1LL * i * pr;
                if (v > T) break;
                comp[(int)v] = true;
                if (i % pr == 0) {
                    mu[(int)v] = 0;
                    break;
                }
                mu[(int)v] = (int8_t)(-mu[i]);
            }
        }
    }

    pref.assign(T + 1, 0);
    for (int i = 1; i <= (int)T; ++i)
        pref[i] = pref[i - 1] + (int)mu[i];
}

static void build_big() {
    // 所有 > T 的查询值都是 n / i 的形式，直接按下标存取，无需哈希表
    bigCnt = n / (T + 1);
    big.assign(bigCnt + 1, 0);

    for (i64 i = bigCnt; i >= 1; --i) {
        i64 x = n / i;
        i64 res = 1;

        // M(x) = 1 - sum_{l=2}^x M(x / l)
        for (i64 l = 2, r; l <= x; l = r + 1) {
            i64 q = x / l;
            r = x / q;
            i64 mq = (q <= T ? (i64)pref[(int)q] : big[(int)(n / q)]);
            res -= (r - l + 1) * mq;
        }
        big[(int)i] = res;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> p;

    T = (i64)pow((long double)n, 2.0L / 3.0L);
    T = max<i64>(T, 1);
    T = min<i64>(T, n);
    T = min<i64>(T, LIMIT);

    build_pref();
    build_big();

    // 数论分块：收集 floor(n / l) 以及 n - q 的前缀积
    vector<i64> qs, prod;
    qs.reserve(2 * (i64)sqrt((long double)n) + 10);
    prod.reserve(2 * (i64)sqrt((long double)n) + 10);

    i64 cur = 1;
    for (i64 l = 2, r; l <= n; l = r + 1) {
        i64 q = n / l;
        r = n / q;
        qs.push_back(q);
        cur = mulmod(cur, n - q);
        prod.push_back(cur);
    }

    // 批量求逆：一次快速幂代替 O(sqrt(n)) 次快速幂
    int G = (int)qs.size();
    i64 invAll = powmod(cur, p - 2);
    for (int i = G - 1; i >= 0; --i) {
        i64 d = n - qs[i];
        i64 prefix = (i == 0 ? 1 : prod[i - 1]);
        i64 inv = mulmod(invAll, prefix);
        invAll = mulmod(invAll, d);
        prod[i] = inv;
    }

    // E = 1 - sum mu(d) * q / (n - q)
    i64 sum = 0;
    i64 lastM = 1;  // M(1)

    for (int i = 0; i < G; ++i) {
        i64 q = qs[i];
        i64 r = n / q;

        i64 curM = getM(r);
        i64 coeff = (curM - lastM) % p;  // sum_{d=l}^{r} mu(d)
        if (coeff < 0) coeff += p;
        lastM = curM;

        i64 term = mulmod(q, prod[i]);   // q / (n - q)
        term = mulmod(term, coeff);
        sum += term;
        if (sum >= p) sum -= p;
    }

    i64 ans = (1 - sum) % p;
    if (ans < 0) ans += p;
    cout << ans << '\n';

    return 0;
}
