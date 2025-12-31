// 蓝桥杯 2022 省赛 C/C++ B 组 · E · X 进制减法
//
// 题意：A、B 是同一套「逐位进制不同」的 X 进制数（每位数制 2..N），求 A-B 可能的最小值（模 1e9+7）。
// 做法：从低位到高位，第 i 位数制取 base_i = max(2, a_i+1, b_i+1)（最小合法进制）；
//   A-B = Σ (a_i - b_i) * Π_{j<i} base_j，按位累加即可（边乘边取模）。
// 复杂度：O(max(Ma, Mb))。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 1000000007LL;

int main() {
    int N, ma, mb;
    if (scanf("%d", &N) != 1) return 0;
    scanf("%d", &ma);
    vector<int> a(ma);
    for (int i = 0; i < ma; ++i) scanf("%d", &a[i]);
    scanf("%d", &mb);
    vector<int> b(mb);
    for (int i = 0; i < mb; ++i) scanf("%d", &b[i]);

    // 统一成「低位在前」，短的高位补 0
    reverse(a.begin(), a.end());
    reverse(b.begin(), b.end());
    int len = max(ma, mb);
    a.resize(len, 0);
    b.resize(len, 0);

    ll res = 0, w = 1;  // w = 低位各位数制之积
    for (int i = 0; i < len; ++i) {
        int base = max(2, max(a[i], b[i]) + 1);  // 该位最小的合法进制
        res = (res + (ll)(a[i] - b[i]) * w) % MOD;
        w = w * base % MOD;
    }
    printf("%lld\n", (res % MOD + MOD) % MOD);
    return 0;
}
