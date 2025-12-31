// 蓝桥杯 2025 省赛 研究生组 · B · IPv6
//
// 题意：8 段 16 位十六进制，每段去前导零（全零写 0）；可把「一段连续的零段」压成 ::，
//       每行只能压一段。求所有 2^128 个地址的最短形式长度之和 mod 1e9+7。
// 做法：长度 = Σ各段长度 + 7 - 最大压缩收益。
//       长度 L 的连续零段收益：内部 2L-1；贴一端 2L-2；整串 13。
//       按「哪些段为零」的 2^8 种模式分类统计：(65535)^(非零段数) 个地址有同一最大收益；
//       各组长度之和按位独立可算（0..65535 的十六进制长度之和 = 257776）。
// 复杂度：O(2^8)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1000000007;
const int G = 8;

static ll save(int L, bool atStart, bool atEnd) {
    if (atStart && atEnd) return 2LL * L - 3;
    if (atStart || atEnd) return 2LL * L - 2;
    return 2LL * L - 1;
}

int main() {
    ll lenSum = 0;                       // 0..65535 的十六进制表示长度之和
    for (int v = 0; v < 65536; ++v) {
        if (v == 0) { ++lenSum; continue; }
        int d = 0;
        for (int t = v; t; t >>= 4) ++d;
        lenSum += d;
    }
    // Σ 各组长度 + 7 个冒号，对全部 2^128 个地址求和
    ll V = 1LL << 16;
    // 2^128 mod MOD
    ll p128 = 1;
    for (int i = 0; i < 128; ++i) p128 = p128 * 2 % MOD;
    ll p112 = 1;
    for (int i = 0; i < 112; ++i) p112 = p112 * 2 % MOD;
    ll total = (G % MOD) * p112 % MOD * (lenSum % MOD) % MOD;
    total = (total + 7 % MOD * p128) % MOD;

    ll sub = 0;                          // 各种零/非零模式下的最大压缩收益之和
    for (int mask = 0; mask < (1 << G); ++mask) {
        int nz = __builtin_popcount((unsigned)mask);   // 非零段个数
        ll ways = 1;
        for (int i = 0; i < nz; ++i) ways = ways * ((V - 1) % MOD) % MOD;
        int best = 0;
        for (int g = 0; g < G;) {
            if (mask >> g & 1) { ++g; continue; }
            int h = g;
            while (h + 1 < G && !((mask >> (h + 1)) & 1)) ++h;
            best = max<long long>(best, save(h - g + 1, g == 0, h == G - 1));
            g = h + 1;
        }
        sub = (sub + ways % MOD * best) % MOD;
    }
    printf("%lld\n", ((total - sub) % MOD + MOD) % MOD);   // 905307083
    return 0;
}
