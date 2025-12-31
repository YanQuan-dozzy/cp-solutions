// 蓝桥杯 2024 省赛 第二场 C/C++ B 组 · H · 质数变革
//
// 题意：新的"质数"= 绝对值只有两个正因子，即带符号质数 …, -7,-5,-3,-2,2,3,5,7,… 。
//   q 个操作：op=1 对 i%k==0 的 a_i 换成"从大到小第 x 个小于它的质数"；op=2 换成"从小到大第 x 个大于它的质数"。
//   所有操作结束后：<0 变 0，>1000000 变 1。
// 做法：把每个值看成带符号质数序列中的"位置 p"：p>=1 表示第 p 个正质数 P[p]，p<=0 表示 -P[1-p]。
//   于是 p 的升序就是数值升序，一次操作只是 p ← p ± x。把每个元素的操作合并：
//   记 s_j = +x(op=2) / -x(op=1)，totalSum = Σ s_j，第一次操作只需把初值换成位置（并修正 ∓1），
//   所以 最终 p = base + totalSum + (首次 op==2 ? -1 : +1)。按 k 把 totalSum 和"最早一次操作"
//   下推给所有 k 的倍数，总复杂度 O(n log n + q)（最坏 O(q·n) 也能接受，但这样更稳）。
// 复杂度：O(MAXP + n log n + q)，MAXP = 1.1e6。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int MAXP = 1100000;          // 只需覆盖 1e6 附近的质数
vector<int> primes;                // primes[0] 是第 1 个正质数 2
vector<int> piCnt;                 // piCnt[v] = <= v 的质数个数
vector<char> isPrimeTab;

void sieve() {
    isPrimeTab.assign(MAXP + 1, 1);
    isPrimeTab[0] = isPrimeTab[1] = 0;
    for (int i = 2; i <= MAXP; ++i)
        if (isPrimeTab[i]) {
            primes.push_back(i);
            for (ll j = (ll)i * i; j <= MAXP; j += i) isPrimeTab[j] = 0;
        }
    piCnt.assign(MAXP + 1, 0);
    for (int i = 1; i <= MAXP; ++i) piCnt[i] = piCnt[i - 1] + (isPrimeTab[i] ? 1 : 0);
}

// 数值 v 在带符号质数序列中"最大质数 < v"的位置 p
ll pMax(ll v) {
    if (v >= 2) return piCnt[(int)(v - 1)];      // 正质数 P[1..pi(v-1)] 都 < v
    ll k = -v;                                   // v <= 1：最大的比 v 小的质数是负质数
    if (k <= 0) return 0;                        // v >= 0 时 -2 就是最大者
    return -(ll)piCnt[(int)k];
}

bool isSignedPrime(ll v) {
    ll a = v < 0 ? -v : v;
    return a >= 2 && a <= MAXP && isPrimeTab[(int)a];
}

// "最小质数 > v" 的位置 = pMax(v) + (v 本身是质数 ? 2 : 1)
ll pMin(ll v) { return pMax(v) + (isSignedPrime(v) ? 2 : 1); }

int main() {
    sieve();
    int n, q;
    if (scanf("%d %d", &n, &q) != 2) return 0;
    vector<ll> a(n + 1);
    for (int i = 1; i <= n; ++i) scanf("%lld", &a[i]);

    vector<ll> sumK(n + 2, 0);        // 该 k 上所有操作的有符号 x 之和
    vector<int> firstIdx(n + 2, -1), firstOp(n + 2, 0);
    vector<char> hasOp(n + 2, 0);
    for (int j = 0; j < q; ++j) {
        int op, k;
        ll x;
        scanf("%d %d %lld", &op, &k, &x);
        if (firstIdx[k] < 0) { firstIdx[k] = j; firstOp[k] = op; }
        hasOp[k] = 1;
        sumK[k] += (op == 2 ? x : -x);
    }

    vector<ll> totalSum(n + 2, 0);
    vector<int> firstOfElem(n + 2, -1), typeOfElem(n + 2, 0);
    for (int k = 1; k <= n; ++k) {
        if (!hasOp[k]) continue;
        for (int i = k; i <= n; i += k) {
            totalSum[i] += sumK[k];
            if (firstOfElem[i] < 0 || firstIdx[k] < firstOfElem[i]) {
                firstOfElem[i] = firstIdx[k];
                typeOfElem[i] = firstOp[k];
            }
        }
    }

    for (int i = 1; i <= n; ++i) {
        ll val;
        if (firstOfElem[i] < 0) {                       // 从未被操作过
            val = a[i];
        } else {
            ll base = (typeOfElem[i] == 2) ? pMin(a[i]) : pMax(a[i]);
            ll p = base + totalSum[i] + (typeOfElem[i] == 2 ? -1 : 1);
            if (p >= 1) {
                // p 过大时数值 > 1e6，直接判 1
                val = (p <= (ll)primes.size()) ? (ll)primes[p - 1] : MAXP + 1LL;
                if (val > 1000000) val = 1;
            } else {
                val = 0;                                 // 负质数 -> 小于 0 -> 0
            }
        }
        printf("%lld%c", val, i == n ? '\n' : ' ');
    }
    return 0;
}
