// 蓝桥杯 2024 国赛 C/C++ A 组 · G · 重复的串
// 题意：长度为 n、仅含小写字母的字符串中，恰好出现两次子串 S 的方案数（模 998244353）。
// 做法：KMP 自动机。状态 (k, t)：k=当前匹配到 S 的前缀长度(0..m-1)，t=已出现次数(0,1,2)。
// 每个字母沿 KMP 失配边转移；完整匹配一次则 t+1，匹配后回到 S 的最长 border 长度。
// 把 3m 个状态建成转移矩阵，矩阵快速幂求走 n 步后的方案数，累加终止于 t=2 的状态。
// 复杂度 O((3m)^3 log n)；m ≤ 30，n ≤ 1e9。
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;

int m;
vector<vector<long long>> matMul(const vector<vector<long long>> &A,
                                 const vector<vector<long long>> &B, int N) {
    vector<vector<long long>> C(N, vector<long long>(N, 0));
    for (int i = 0; i < N; ++i)
        for (int k = 0; k < N; ++k) {
            if (A[i][k] == 0) continue;
            long long aik = A[i][k];
            for (int j = 0; j < N; ++j)
                C[i][j] = (C[i][j] + aik * B[k][j]) % MOD;
        }
    return C;
}

vector<vector<long long>> matPow(vector<vector<long long>> base, long long e, int N) {
    vector<vector<long long>> R(N, vector<long long>(N, 0));
    for (int i = 0; i < N; ++i) R[i][i] = 1;
    while (e > 0) {
        if (e & 1) R = matMul(R, base, N);
        base = matMul(base, base, N);
        e >>= 1;
    }
    return R;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string S;
    long long n;
    cin >> S >> n;
    m = (int)S.size();

    // KMP 失配数组 fail
    vector<int> fail(m, 0);
    for (int i = 1, k = 0; i < m; ++i) {
        while (k > 0 && S[k] != S[i]) k = fail[k - 1];
        if (S[k] == S[i]) ++k;
        fail[i] = k;
    }

    // trans[k][c]：当前匹配前缀长度 k，追加字母 c 后的前缀长度
    vector<array<int, 26>> trans(m);
    for (int k = 0; k < m; ++k) {
        for (int c = 0; c < 26; ++c) {
            int kk = k;
            char ch = char('a' + c);
            while (kk > 0 && S[kk] != ch) kk = fail[kk - 1];
            if (S[kk] == ch) ++kk;
            trans[k][c] = kk;
        }
    }

    int N = 3 * m;
    auto idx = [&](int t, int k) { return t * m + k; };
    vector<vector<long long>> M(N, vector<long long>(N, 0));

    for (int t = 0; t < 3; ++t) {
        for (int k = 0; k < m; ++k) {
            for (int c = 0; c < 26; ++c) {
                int kk = trans[k][c];
                if (kk == m) {
                    if (t < 2)  // 第三次及以后出现的路径不计入答案
                        ++M[idx(t, k)][idx(t + 1, fail[m - 1])];
                } else {
                    ++M[idx(t, k)][idx(t, kk)];
                }
            }
        }
    }

    vector<vector<long long>> P = matPow(M, n, N);
    long long ans = 0;
    for (int k = 0; k < m; ++k) ans = (ans + P[0][idx(2, k)]) % MOD;
    cout << ans << '\n';
    return 0;
}
