// 蓝桥杯 2021 省赛 C/C++ A 组 · F · 砝码称重
// 题意：N 个砝码，每个可放在天平左盘、右盘或不用，问能称出多少种不同的正重量。
// 做法：可达和 DP。记 sum = 总重量，用长度 2*sum+1 的布尔数组表示 [-sum, sum] 上的可达和
//       （下标 s 对应和 s - sum）；每加一个砝码 w，新状态 = 旧状态 ∪ 旧+w ∪ 旧-w。
//       最后统计正数半边被标记的个数。
// 复杂度：O(N * sum) = 100 * 200001 级别。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<int> w(n);
    int sum = 0;
    for (int &x : w) {
        cin >> x;
        sum += x;
    }
    int off = sum, sz = 2 * sum + 1;
    vector<char> cur(sz, 0), nxt(sz, 0);
    cur[off] = 1;  // 一个都不用，和为 0
    for (int x : w) {
        fill(nxt.begin(), nxt.end(), 0);
        for (int s = 0; s < sz; ++s) {
            if (!cur[s]) continue;
            nxt[s] = 1;                  // 不放这个砝码
            if (s + x < sz) nxt[s + x] = 1;  // 放在另一盘，和增大
            if (s - x >= 0) nxt[s - x] = 1;  // 放在同侧，和减小
        }
        cur.swap(nxt);
    }
    int ans = 0;
    for (int s = off + 1; s < sz; ++s)
        if (cur[s]) ++ans;
    cout << ans << '\n';
    return 0;
}
