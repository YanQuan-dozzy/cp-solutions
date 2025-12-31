// 蓝桥杯 2024 国赛 C/C++ C 组 · F · 挑苹果
// 洛谷 P12315  https://www.luogu.com.cn/problem/P12315
// 题意：选一个偏移量 x，使尽可能多的苹果满足 (a_i+x) mod k ≤ t。
// 做法：条件等价于 a_i mod k 落在长度为 t+1 的环形连续区间内；排序余数后双指针滑窗求最大覆盖。
// 复杂度 O(n log n)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long k, t;
    cin >> n >> k >> t;

    vector<long long> r(n);
    for (int i = 0; i < n; ++i) {
        long long a;
        cin >> a;
        r[i] = a % k;
    }
    sort(r.begin(), r.end());

    vector<long long> d = r;
    for (long long x : r) d.push_back(x + k);  // 破环为链

    int ans = 0, j = 0;
    for (int i = 0; i < n; ++i) {
        while (j < (int)d.size() && d[j] - d[i] <= t) ++j;
        ans = max(ans, j - i);
    }
    cout << ans << "\n";
    return 0;
}
