// 蓝桥杯 2024 国赛 C/C++ B 组 · F · 数位翻转
// 题意：选择至多 m 个互不相交的区间，把区间内每个数 x 变成二进制翻转后的 f(x)，最大化数组总和。
// 做法：区间 DP。dp0[j]：处理完前缀、当前不在翻转区间内、已开 j 个区间的最大和；
//       dp1[j]：当前位于翻转区间内、已开 j 个区间的最大和。
//       转移：不翻当前元素从 dp0/dp1 继承；翻当前元素可延续旧区间，或从 dp0[j-1] 新开区间。
// 复杂度：O(nm)；n,m≤1000，a_i≤1e9，总和用 long long。
#include <bits/stdc++.h>
using namespace std;

const long long NEG = -(1LL << 60);

// 翻转 x 的二进制数位（无前导 0），如 11=(1011)_2 -> 13=(1101)_2
int flipBin(int x) {
    if (x == 0) return 0;
    int r = 0;
    while (x) {
        r = (r << 1) | (x & 1);
        x >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<int> a(n);
    for (int &x : a) cin >> x;

    vector<long long> dp0(m + 1, 0), dp1(m + 1, NEG);

    for (int i = 0; i < n; ++i) {
        int b = flipBin(a[i]);
        vector<long long> n0(m + 1), n1(m + 1);
        for (int j = 0; j <= m; ++j) {
            // 不在区间内：上一步在区间内或外均可，当前元素取原值
            n0[j] = max(dp0[j], dp1[j]) + a[i];
            // 在区间内：延续旧区间，或从区间外新开一个区间
            n1[j] = dp1[j] + b;
            if (j >= 1) n1[j] = max(n1[j], dp0[j - 1] + b);
        }
        dp0.swap(n0);
        dp1.swap(n1);
    }

    long long ans = 0;
    for (int j = 0; j <= m; ++j) ans = max(ans, max(dp0[j], dp1[j]));
    cout << ans << "\n";
    return 0;
}
