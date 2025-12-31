// 蓝桥杯 2025 省赛 C/C++ B 组 · B · 客流量上限
// 结果填空，答案 781448427 = 2^1012 mod (1e9+7)。
// 设 A_m=2025，由 (m,m) 得 m²≥2025²-2025，故 A_2025=2025；
// 再由 (i,2025) 得 A_i×2025≤2025i+2025，即 A_i≤i+1；
// 由 (i,i) 得 A_i≤⌊√(i²+2025)⌋，i≥1013 时即为 A_i≤i。
// 这两条对全部 (i,j) 充分（两个 +1 只在 i,j≤1012 出现，i+j+1≤2025）。
// 按值从大到小放位置计数：v≥1014 只剩 1 个可选位置，v=1013 有 2 个，v≤1012 各有 2 个，
// 故方案数 2^1012。
// 复杂度 O(log 1012)。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 1000000007LL;

ll qpow(ll a, ll b) {
    ll r = 1 % MOD;
    while (b) {
        if (b & 1) r = r * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return r;
}

int main() {
    printf("%lld\n", qpow(2, 1012));  // 781448427
    return 0;
}
