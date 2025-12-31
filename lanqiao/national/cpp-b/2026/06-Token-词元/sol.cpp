// 蓝桥杯 2026 国赛 C/C++ B 组 · F · Token 词元
// 组别：C/C++ B 组
// 洛谷 P16798  https://www.luogu.com.cn/problem/P16798
// 题意：先由 p_i 算出 c_i（相邻接口中消耗小于 p_i 的个数），再给每个接口分配正整数等级 a_i，
//       相邻位置按 c 的大小关系决定 a 的升降，c 相等时不作约束；要求等级总和最小。
// 做法：先全部置 1；左到右处理“左 < 右”的上升关系，右到左处理“左 > 右”的下降关系，
//       各方向只把被要求更大的一侧抬高，类似糖果评分的两遍扫描，所得即为最小合法等级。
// 复杂度：O(n)，等级与总和用 long long 防止溢出。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> p(n);
    for (auto &x : p) cin >> x;

    vector<int> c(n, 0);
    for (int i = 0; i < n; ++i) {
        if (i > 0 && p[i - 1] < p[i]) ++c[i];
        if (i + 1 < n && p[i + 1] < p[i]) ++c[i];
    }

    vector<long long> a(n, 1);
    // 左到右：处理 c_i < c_{i+1}，即 a_i < a_{i+1}。
    for (int i = 0; i + 1 < n; ++i) {
        if (c[i] < c[i + 1]) a[i + 1] = max(a[i + 1], a[i] + 1);
    }
    // 右到左：处理 c_i > c_{i+1}，即 a_i > a_{i+1}。
    for (int i = n - 2; i >= 0; --i) {
        if (c[i] > c[i + 1]) a[i] = max(a[i], a[i + 1] + 1);
    }

    long long ans = 0;
    for (long long x : a) ans += x;
    cout << ans << '\n';
    return 0;
}
