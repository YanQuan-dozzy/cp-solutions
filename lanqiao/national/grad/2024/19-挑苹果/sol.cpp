// 蓝桥杯 2024 国赛 研究生组 · S · 挑苹果
// 每个苹果的余数 r_i = a_i mod k；选 x 后被选中的余数落在长度为 t+1 的
// 环形连续区间 [(-x) mod k, (-x+t) mod k] 内。排序余数后在环形数组上滑动窗口求最大覆盖。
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

    // 区间长度（余数个数）；若 t+1 ≥ k 则全部可选
    long long len = t + 1;
    if (len >= k) {
        cout << n << "\n";
        return 0;
    }

    // 环形复制一份，值 +k，便于双指针
    vector<long long> v(2 * n);
    for (int i = 0; i < n; ++i) {
        v[i] = r[i];
        v[i + n] = r[i] + k;
    }

    int ans = 0;
    int j = 0;
    for (int i = 0; i < n; ++i) {
        while (j < 2 * n && v[j] - v[i] < len) ++j;
        ans = max(ans, min(j - i, n));
    }
    cout << ans << "\n";
    return 0;
}
