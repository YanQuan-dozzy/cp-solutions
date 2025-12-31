// 蓝桥杯 2023 国赛 C/C++ B 组 · D · 合并数列
// 编程：两个和相同的数组，每次可合并相邻两项为其和，求让两数组变得完全相同的最少合并次数。
// 做法：双指针维护两段当前已合并的前缀和；前缀和相等则对齐一段，较小的一段继续并入下一项并计一次合并。
// 复杂度 O(n+m)；前缀和最大约 1e10，用 long long。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<long long> a(n), b(m);
    for (auto &x : a) cin >> x;
    for (auto &x : b) cin >> x;

    long long sa = 0, sb = 0;  // 两段当前正在对齐的前缀和
    int i = 0, j = 0;
    long long ans = 0;

    while (i < n || j < m) {
        if (sa == sb) {
            // 已对齐，各自取下一项开始新的一段
            sa += a[i++];
            sb += b[j++];
        } else if (sa < sb) {
            // a 段偏小，继续合并 a 的下一项
            sa += a[i++];
            ++ans;
        } else {
            sb += b[j++];
            ++ans;
        }
    }

    cout << ans << "\n";
    return 0;
}
