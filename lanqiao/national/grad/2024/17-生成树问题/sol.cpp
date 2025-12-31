// 蓝桥杯 2024 国赛 研究生组 · Q · 生成树问题
// 合法生成树：除 1 外每个点都有编号更小的邻点，等价于每个 i>1 选一个更小的父结点
// （自动构成以 1 为根的递增树）。
// x·y 为完全平方数 ⟺ x,y 的平方自由部分相同；同组边权 1，异组边权 0。
// 对结点 i，更小且同组的有 c_i 个：同组父结点 c_i 种（权 1），异组 i-1-c_i 种（权 0）。
// 方案数分布即多项式 ∏((i-1-c_i) + c_i·z) 的系数。
//
// 原 O(n²) 多项式背包只能过 n≤5000 的 60% 数据。这里把所有一次因子收集起来，
// 用分治 + NTT（模数 998244353 为 NTT 模数，原根 3）相乘，
// 复杂度 O(d log² d)，d 为非恒定因子个数，可过 n≤3×10^5。
#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;
const int G = 3;

int modPow(long long a, long long e) {
    long long r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return (int)r;
}

void ntt(vector<int> &a, bool invert) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        int wlen = modPow(G, (MOD - 1) / len);
        if (invert) wlen = modPow(wlen, MOD - 2);
        for (int i = 0; i < n; i += len) {
            long long w = 1;
            int half = len / 2;
            for (int j = 0; j < half; ++j) {
                int u = a[i + j];
                int v = (int)(a[i + j + half] * w % MOD);
                a[i + j] = (u + v) % MOD;
                a[i + j + half] = (u - v + MOD) % MOD;
                w = w * wlen % MOD;
            }
        }
    }
    if (invert) {
        int invN = modPow(n, MOD - 2);
        for (int &x : a) x = (int)((long long)x * invN % MOD);
    }
}

vector<int> multiply(vector<int> a, vector<int> b) {
    int need = (int)a.size() + (int)b.size() - 1;
    int n = 1;
    while (n < need) n <<= 1;
    a.resize(n);
    b.resize(n);
    ntt(a, false);
    ntt(b, false);
    for (int i = 0; i < n; ++i) a[i] = (int)((long long)a[i] * b[i] % MOD);
    ntt(a, true);
    a.resize(need);
    return a;
}

// 分治乘一次因子：factors[idx] = {常数项, 一次项}
vector<int> solve(int l, int r, const vector<pair<int, int>> &factors) {
    if (l == r) return {factors[l].first, factors[l].second};
    int mid = (l + r) / 2;
    return multiply(solve(l, mid, factors), solve(mid + 1, r, factors));
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    // 筛最小质因子，求每个数的平方自由部分
    vector<int> spf(n + 1, 0);
    for (int i = 2; i <= n; ++i) {
        if (spf[i] == 0) {
            spf[i] = i;
            for (long long j = 1LL * i * i; j <= n; j += i)
                if (spf[j] == 0) spf[j] = i;
        }
    }
    vector<int> sf(n + 1, 1);
    for (int i = 2; i <= n; ++i) {
        int x = i;
        while (x > 1) {
            int p = spf[x], cnt = 0;
            while (x % p == 0) { x /= p; ++cnt; }
            if (cnt & 1) sf[i] *= p;
        }
    }

    unordered_map<int, long long> groupCnt;
    groupCnt[sf[1]] = 1;  // 根结点 1 已在集合中

    long long scalar = 1;
    vector<pair<int, int>> factors;

    for (int i = 2; i <= n; ++i) {
        long long c = groupCnt[sf[i]];
        long long A = (i - 1 - c) % MOD;  // 权 0 父结点数
        long long B = c % MOD;            // 权 1 父结点数
        if (B == 0) {
            scalar = scalar * A % MOD;
        } else {
            factors.push_back({(int)A, (int)B});
        }
        ++groupCnt[sf[i]];
    }

    vector<int> poly;
    if (factors.empty()) {
        poly = {(int)scalar};
    } else {
        poly = solve(0, (int)factors.size() - 1, factors);
        for (int &x : poly) x = (int)((long long)x * scalar % MOD);
    }

    for (int k = 0; k < n; ++k) {
        cout << (k < (int)poly.size() ? poly[k] : 0) << "\n";
    }
    return 0;
}
