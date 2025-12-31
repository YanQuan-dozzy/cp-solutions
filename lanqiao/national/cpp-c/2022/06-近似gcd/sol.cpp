// 蓝桥杯 2022 国赛 C/C++ C 组 · F · 近似 GCD
// 题意：统计长度 ≥2、最多改一个元素后 GCD 可为 g 的子数组个数。
// 做法：能被 g 整除的元素无需改，不能整除的元素每个需要改一次；滑动窗口维护“不整除元素数 ≤1”，
//       以右端点 r 结尾的合法长度 ≥2 子数组数为 r-l。复杂度 O(n)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    long long g;
    cin >> n >> g;
    vector<long long> a(n);
    for (auto &v : a) cin >> v;

    long long ans = 0;
    int l = 0, bad = 0;
    for (int r = 0; r < n; ++r) {
        if (a[r] % g != 0) ++bad;
        while (bad > 1) {
            if (a[l] % g != 0) --bad;
            ++l;
        }
        ans += max(0, r - l);  // 窗口内长度 ≥2 的以 r 结尾子数组数
    }
    cout << ans << "\n";
    return 0;
}
