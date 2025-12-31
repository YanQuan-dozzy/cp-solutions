// 蓝桥杯 2025 国赛 C/C++ C 组 · H · 正方形构造
// 洛谷 P12883  https://www.luogu.com.cn/problem/P12883
// 题意：四点 O(0,0)、P(-a_i,a_j)、Q(a_p,a_q)、R=P+Q 构成正方形，统计互不相同的有序四元组。
// 推导：平行四边形为正方形当且仅当 OP⊥OQ 且 |OP|=|OQ|；联立可推出必有 p 的值 = j 的值、
//       q 的值 = i 的值。于是：
//       - 四个下标取同一值 v：A_{c_v}^4；
//       - 分属两个不同值 v,u：有序选取 c_v(c_v-1)·c_u(c_u-1)。
// 做法：freq[v] 计数；令 f_v=c_v(c_v-1)，S1=Σf_v，跨值贡献 = S1²-Σf_v²，同值贡献 = ΣA_{c_v}^4。
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> freq(1001, 0);
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        ++freq[x];
    }

    long long S1 = 0, sumF2 = 0, same = 0;
    for (int v = 1; v <= 1000; ++v) {
        long long c = freq[v];
        long long f = c * (c - 1);
        S1 = (S1 + f) % MOD;
        sumF2 = (sumF2 + f * f) % MOD;
        if (c >= 4) {
            same = (same + c * (c - 1) % MOD * (c - 2) % MOD * (c - 3)) % MOD;
        }
    }

    long long cross = (S1 * S1 % MOD - sumF2 + MOD) % MOD;
    long long ans = (same + cross) % MOD;
    cout << ans << "\n";
    return 0;
}
