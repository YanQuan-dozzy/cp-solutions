// 蓝桥杯 2024 国赛 C/C++ A 组 · I · 异或路径
// 题意：节点 x>1 连向 floor(sqrt(x))，边权 x−floor(sqrt(x))²；求所有简单路径异或和（非 0）的乘积模 998244353。
// 根前缀异或 D[1]=0，D[x]=D[floor√x] ⊕ (x−floor√x)²；路径 u-v 价值 = D[u]⊕D[v]。
// 满分做法（n≤1e9）：边权 w=x−k²=j∈[0,2k]≤63244<2^16，故所有 D[x] 落在 [0,65535]。
// 按块 k 分组：块 k 覆盖 x∈[k²,(k+1)²−1]，D[x]=D[k]⊕j（j=0..2k）。
// 完整块把区间 [0,2k] 在 16 位 trie 上分解为 O(16) 个对齐子树，XOR D[k] 映射后在子树节点打 +1 标记，
// 最后 DFS 下推得到 cnt[]；合并用 16 位 XOR FWT 求 E[t]=Σ_{a⊕b=t}cnt[a]cnt[b]。
// 复杂度 O(√n·16 + 16·2^16)，n=1e9 可在毫秒级完成。
#include <bits/stdc++.h>
using namespace std;

const int BITS = 16;
const int N = 1 << BITS;
const long long MOD = 998244353;

// mark[l][p]：第 l 层、前 l 位前缀 p（高位对齐存到低 l 位）的子树标记
vector<vector<long long>> mark;

// 把叶子区间 [0,R] 分解为 trie 对齐子树；c 为异或常量，映射到异或后的子树节点
void addRange(int l, int p, int lo, int hi, long long R, int c, long long delta) {
    if (hi <= R) {
        int mp = p ^ (c >> (BITS - l));
        mark[l][mp] += delta;
        return;
    }
    int mid = (lo + hi) / 2;
    addRange(l + 1, p << 1, lo, mid, R, c, delta);
    if (R > mid) addRange(l + 1, (p << 1) | 1, mid + 1, hi, R, c, delta);
}

long long isqrtll(long long x) {
    long long r = (long long)sqrtl((long double)x);
    while ((r + 1) * (r + 1) <= x) ++r;
    while (r * r > x) --r;
    return r;
}

void fwt(vector<__int128>& a, bool invert) {
    for (int len = 2; len <= N; len <<= 1) {
        int half = len >> 1;
        for (int i = 0; i < N; i += len) {
            for (int j = i; j < i + half; ++j) {
                __int128 u = a[j], v = a[j + half];
                a[j] = u + v;
                a[j + half] = u - v;
            }
        }
    }
    if (invert) {
        for (int i = 0; i < N; ++i) a[i] /= N;
    }
}

long long qpow(long long a, long long e) {
    long long r = 1;
    a %= MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n;
    cin >> n;

    long long K = isqrtll(n);

    // 只需要 k≤K 的 D[k]，O(√n) 递推
    vector<int> Dv(K + 1, 0);
    for (long long x = 2; x <= K; ++x) {
        long long kx = isqrtll(x);
        Dv[x] = Dv[kx] ^ (int)(x - kx * kx);
    }

    mark.assign(BITS + 1, {});
    for (int l = 0; l <= BITS; ++l) mark[l].assign(1 << l, 0);

    for (long long k = 1; k <= K; ++k) {
        long long L = k * k;
        long long R = min((k + 1) * (k + 1) - 1, n);
        long long jmax = R - L;
        addRange(0, 0, 0, N - 1, jmax, Dv[k], 1);
    }

    // 标记下推到叶子，得到 cnt[v]
    vector<long long> cnt(N, 0);
    for (int l = 0; l < BITS; ++l) {
        for (int p = 0; p < (1 << l); ++p) {
            mark[l + 1][p << 1] += mark[l][p];
            mark[l + 1][(p << 1) | 1] += mark[l][p];
        }
    }
    for (int v = 0; v < N; ++v) cnt[v] = mark[BITS][v];

    // XOR 卷积：E[t] = Σ_{a⊕b=t} cnt[a]·cnt[b]（有序对）
    vector<__int128> a(N);
    for (int v = 0; v < N; ++v) a[v] = cnt[v];
    fwt(a, false);
    for (int i = 0; i < N; ++i) a[i] = a[i] * a[i];
    fwt(a, true);

    long long ans = 1;
    for (int t = 1; t < N; ++t) {
        long long E = (long long)a[t];  // 有序对数；t>0 时无序对为 E/2
        if (E > 0) ans = ans * qpow(t, E / 2) % MOD;
    }

    cout << ans << '\n';
    return 0;
}
