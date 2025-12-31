// 蓝桥杯 2024 国赛 研究生组 · D · 限流器
// 按固定时间桶 [kN, (k+1)N) 统计请求次数，每桶最多成功 M 次，超出失败。
// 复杂度 O(L log L)（用 map 分桶），数据范围 L ≤ 1000。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, L;
    cin >> N >> M >> L;

    map<int, int> cnt;  // 桶编号 -> 该桶内请求次数
    for (int i = 0; i < L; ++i) {
        int t;
        cin >> t;
        ++cnt[t / N];  // 第 k 个时间区间：[kN, (k+1)N)
    }

    long long ans = 0;
    for (const auto &[k, c] : cnt) {
        ans += min(c, M);  // 每桶前 M 次成功，其余失败
    }
    cout << ans << "\n";
    return 0;
}
