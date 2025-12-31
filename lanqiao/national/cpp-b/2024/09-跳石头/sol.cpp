// 蓝桥杯 2024 国赛 C/C++ B 组 · I · 跳石头
// 题意：石头 i 可跳到 i+c_i 或 2i（不超过 n）。从某块石头出发，所有可能经过石头上的
//       权值去重后的个数为得分，求最大得分。
// 做法：图是只向更大下标走的 DAG。bitset 记录从 i 出发可达的权值集合：
//       bs[i] = {c_i} ∪ bs[i+c_i] ∪ bs[2i]，按下标从大到小递推，取集合大小最大值。
// 复杂度：O(n^2 / 64)；n≤40000，c_i≤n，bitset 数组约 200MB（评测内存 512MB）。
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 40005;
bitset<MAXN> bs[MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> c(n + 1);
    for (int i = 1; i <= n; ++i) cin >> c[i];

    int ans = 0;
    for (int i = n; i >= 1; --i) {
        bs[i].set(c[i]);
        if (i + c[i] <= n) bs[i] |= bs[i + c[i]];
        if (2 * i <= n) bs[i] |= bs[2 * i];
        ans = max(ans, (int)bs[i].count());
    }
    cout << ans << "\n";
    return 0;
}
