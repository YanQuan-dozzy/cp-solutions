// 蓝桥杯 2025 国赛 C/C++ A 组 · C · 土地整平计划
// 思路：枚举最终整平后的目标高度 x。所有非 x 的格子按连续段划分，每一段恰好需要一次
// 区间操作（代价 x）。因此目标高度 x 的代价 = x × 非 x 连续段数。
// 段数 = 左端未贴边(首位置>1) + 相邻同值不连续的间隔数 + 右端未贴边(末位置<n)。
// 取所有 x 的最小代价。复杂度 O(n)，n ≤ 1e6。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> h(n + 1);
    map<int, vector<int>> pos; // 高度 -> 出现下标（按从左到右）
    for (int i = 1; i <= n; ++i) {
        cin >> h[i];
        pos[h[i]].push_back(i);
    }
    long long ans = LLONG_MAX;
    for (auto &[x, p] : pos) {
        int runs = 0;
        if (p.front() > 1) ++runs;
        for (int j = 1; j < (int)p.size(); ++j)
            if (p[j] != p[j - 1] + 1) ++runs;
        if (p.back() < n) ++runs;
        ans = min(ans, (long long)x * runs);
    }
    cout << ans << '\n';
    return 0;
}
