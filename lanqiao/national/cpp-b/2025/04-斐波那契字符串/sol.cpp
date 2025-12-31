// 蓝桥杯 2025 国赛 C/C++ B 组 · D · 斐波那契字符串
// 题意：S1=0, S2=1, Sn=S(n-2)+S(n-1)，求 SN 中逆序对（1 在 0 前）个数 mod 1e9+7。
// 做法：记 z[i]/o[i] 为 Si 中 0/1 个数，f[i] 为逆序对数。拼接 S(n-2)+S(n-1) 时，
//       跨段逆序对 = S(n-2) 中 1 的个数 × S(n-1) 中 0 的个数。预处理到 1e5 即可。
// 复杂度：O(maxN) 预处理，O(1) 回答询问。
#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;
const int MAXN = 100000;

int z[MAXN + 1], o[MAXN + 1], f[MAXN + 1];

int main() {
    z[1] = 1;          // S1 = "0"
    o[2] = 1;          // S2 = "1"
    for (int i = 3; i <= MAXN; ++i) {
        z[i] = (z[i - 1] + z[i - 2]) % MOD;
        o[i] = (o[i - 1] + o[i - 2]) % MOD;
        f[i] = (f[i - 1] + f[i - 2] + 1LL * o[i - 2] * z[i - 1]) % MOD;
    }
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        cout << f[n] << "\n";
    }
    return 0;
}
