// 蓝桥杯 2025 国赛 研究生组 · I · 山峰子序列（洛谷 P15442）
// 题意：最长子序列可划分成若干“中点为峰、左严格升、右严格降”的山峰块，块间首尾相接。
// 做法：两态 DP。up[i] 表示以 i 结尾且当前处于上升段的最长长度；down[i] 表示处于下降段。
//       上升段可接更大值；下降段可接更小值；下降段谷底可重新开启上升段；上升段峰顶可转入下降段。
// 复杂度：O(n^2)，n<=2000。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;

    vector<int> up(n, 1), down(n, 1);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < i; ++j) {
            if (a[j] < a[i]) {
                up[i] = max(up[i], up[j] + 1);   // 延续上升
                up[i] = max(up[i], down[j] + 1); // 谷底重开上升
            }
            if (a[j] > a[i]) {
                down[i] = max(down[i], down[j] + 1); // 延续下降
                down[i] = max(down[i], up[j] + 1);   // 峰顶转入下降
            }
        }
    }

    int ans = 0;
    for (int i = 0; i < n; ++i) ans = max({ans, up[i], down[i]});
    cout << ans << "\n";
    return 0;
}
