// 蓝桥杯 2021 国赛 C/C++ B 组 · H · 二进制问题
// 题意：统计 1..N 中二进制恰好含 K 个 1 的数的个数；N ≤ 1e18，K ≤ 50。
// 做法：数位组合计数。按 N 的二进制从高位到低位扫描；遇到 N 的 1 位时，把该位放 0，
//       低位还需选 need 个 1，贡献 C(低位个数, need)；最后再判断 N 本身是否含 K 个 1。
// 复杂度 O(log N)，组合数用 64 以内杨辉表；答案不超过 N，long long 足够。
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
ll C[64][64];

int main() {
    for (int i = 0; i <= 61; ++i) {
        C[i][0] = C[i][i] = 1;
        for (int j = 1; j < i; ++j) C[i][j] = C[i - 1][j - 1] + C[i - 1][j];
    }

    ll N;
    int K;
    cin >> N >> K;

    ll ans = 0;
    int used = 0;  // 已在高位取走的 1 的个数
    for (int i = 60; i >= 0; --i) {
        if (!((N >> i) & 1)) continue;
        int rem = i;             // 当前位之后还有 rem 个低位
        int need = K - used;
        if (need >= 0 && need <= rem) ans += C[rem][need];
        ++used;
    }
    if (used == K) ++ans;        // N 本身
    cout << ans << "\n";
    return 0;
}
