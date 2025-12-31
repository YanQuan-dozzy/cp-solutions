// 蓝桥杯 2022 省赛 C/C++ A 组 I · 数的拆分
//
// 题意：多次询问 a（<=1e18）能否写成 x1^y1 * x2^y2（x>=1，y>=2）。
// 做法：a = p^2*q^3 与所求等价（每个指数 y>=2 都能拆成 2 与 3 的非负组合，反之亦然），
//       进一步等价于「a 的每个质因子指数都不等于 1」。于是先试除 <=1e4 的质数，
//       指数出现 1 立即判 no；剩下部分的所有质因子都 >1e4，最多只有 4 个质因子，
//       此时它不含指数 1 <=> 它是完全平方数或完全立方数（(2,3) 型最小也要 1e4^5>1e18）。
// 复杂度：O(T * 1229)。
#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;
typedef long long ll;

const int LIM = 10000;
vector<int> primes;

void initPrime() {
    vector<bool> comp(LIM + 1, false);
    for (int i = 2; i <= LIM; ++i) {
        if (!comp[i]) {
            primes.push_back(i);
            if ((ll)i * i <= LIM)
                for (ll j = (ll)i * i; j <= LIM; j += i) comp[j] = true;
        }
    }
}

ull isqrt(ull a) {
    ull r = (ull)sqrtl((long double)a);
    while (r > 0 && r > a / r) --r;          // 防溢出：r*r > a
    while ((r + 1) <= a / (r + 1)) ++r;
    return r;
}

ull icbrt(ull a) {
    ull r = (ull)cbrtl((long double)a);
    while (r > 0 && r > a / r / r) --r;
    while ((r + 1) <= a / (r + 1) / (r + 1)) ++r;
    return r;
}

bool solve(ull a) {
    if (a == 1) return true;
    for (int p : primes) {
        if (a == 1) return true;
        if ((ull)p * p > a) return false;    // a 是大于 p 的质数 => 指数 1
        if (a % p == 0) {
            int c = 0;
            while (a % p == 0) {
                a /= p;
                ++c;
            }
            if (c == 1) return false;
        }
    }
    if (a == 1) return true;
    ull s = isqrt(a);
    if (s * s == a) return true;
    ull c = icbrt(a);
    if (c * c * c == a) return true;
    return false;
}

int main() {
    initPrime();
    int T;
    scanf("%d", &T);
    while (T--) {
        ull a;
        scanf("%llu", &a);
        puts(solve(a) ? "yes" : "no");
    }
    return 0;
}
