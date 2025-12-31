// 蓝桥杯 2021 国赛 C/C++ B 组 · G · 异或变换
// 题意：每个时刻 s'_1=s_1，s'_i=s_{i-1} xor s_i，求变换 t 次后的串；t 可达 1e18。
// 做法：变换是 GF(2) 上的线性算子。由 Lucas 定理，做 2^b 次后 s'_i = s_i xor s_{i-2^b}。
//       把 t 按二进制拆成若干 2^b 依次复合即可；复杂度 O(n·popcount(t))，无需逐时刻模拟。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    long long t;
    string s;
    cin >> n >> t >> s;
    vector<int> a(n + 1), b(n + 1);
    for (int i = 1; i <= n; ++i) a[i] = s[i - 1] - '0';

    for (int bit = 0; bit < 60; ++bit) {
        if (!(t >> bit & 1)) continue;
        long long d = 1LL << bit;
        if (d >= n) continue;  // 位移越出串长，该项为 0，串不变
        for (int i = 1; i <= n; ++i) {
            b[i] = a[i];
            if (i > d) b[i] ^= a[i - d];
        }
        swap(a, b);
    }
    for (int i = 1; i <= n; ++i) cout << a[i];
    cout << "\n";
    return 0;
}
