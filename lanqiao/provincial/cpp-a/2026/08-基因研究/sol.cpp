// 蓝桥杯 2026 省赛 C/C++ A 组 · H · 基因研究
// 组别：C/C++ A 组
// 洛谷 P16231  https://www.luogu.com.cn/problem/P16231
// 题意：长度 n 的序列每位独立按给定分布取 A/T/G/C，求包含易感串 s（长度 m）作为子串的概率，模 998244353。
// 做法：KMP 自动机 + DP。状态 j = 当前串的最长「既是后缀又是 s 前缀」的长度（0..m-1），
//       只保留还未出现完整 s 的概率。逐位转移，若转移到 m 说明这一位后出现 s，直接丢弃。
//       答案 = 1 - 全部未出现概率之和。
//       转移表 go[j][c] 由 KMP 的 fail 链预处理，O(m * 4)。
// 复杂度：O(nm * 4)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const ll MOD = 998244353;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    char s[3005];
    scanf("%s", s);

    // 字符映射：A=0, T=1, G=2, C=3
    auto id = [](char c) {
        if (c == 'A') return 0;
        if (c == 'T') return 1;
        if (c == 'G') return 2;
        return 3;
    };

    // KMP fail
    vector<int> fail(m + 1, 0);
    for (int i = 1; i < m; ++i) {
        int k = fail[i];
        while (k > 0 && s[i] != s[k]) k = fail[k];
        if (s[i] == s[k]) ++k;
        fail[i + 1] = k;
    }

    // 自动机转移：go[j][c] = 在已匹配前缀 j 后接字符 c 的新匹配长度
    vector<array<int, 4>> go(m + 1);
    for (int j = 0; j <= m; ++j) {
        for (int c = 0; c < 4; ++c) {
            if (j < m && id(s[j]) == c) {
                go[j][c] = j + 1;
            } else {
                go[j][c] = (j == 0) ? 0 : go[fail[j]][c];
            }
        }
    }

    vector<ll> dp(m, 0), ndp(m, 0);
    dp[0] = 1;
    for (int i = 0; i < n; ++i) {
        ll p[4];
        for (int c = 0; c < 4; ++c) scanf("%lld", &p[c]);
        fill(ndp.begin(), ndp.end(), 0);
        for (int j = 0; j < m; ++j) {
            if (!dp[j]) continue;
            for (int c = 0; c < 4; ++c) {
                if (!p[c]) continue;
                int nj = go[j][c];
                if (nj == m) continue;             // 已经出现完整易感串，不计入「未出现」
                ndp[nj] = (ndp[nj] + dp[j] * p[c]) % MOD;
            }
        }
        dp.swap(ndp);
    }

    ll avoid = 0;
    for (int j = 0; j < m; ++j) avoid = (avoid + dp[j]) % MOD;
    ll ans = (1 - avoid) % MOD;
    if (ans < 0) ans += MOD;
    printf("%lld\n", ans);
    return 0;
}
