// 蓝桥杯 2025 国赛 研究生组 · E · 宗门大比
// 题意：安排 m 次切磋（高胜低，低者 -1，平局不变），求小蓝最优排名。
// 思路：排在小蓝前面的是功力更高者，以及功力相同且站位更靠左者。
//       每次切磋可让一名对手 -1（用不败的高功力弟子作胜者反复切磋）。
//       把每名“领先者”被压到不再领先所需的次数作为代价，从低到高依次使用 m 次切磋；
//       剩余领先者数 +1 即最优排名。功力等于全局最大值者无法被压低，记为不可达。
// 复杂度：O(n log n)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;
    vector<int> a(n + 1);
    int mx = 0;
    for (int i = 1; i <= n; ++i) { cin >> a[i]; mx = max(mx, a[i]); }

    int b = a[k];
    vector<int> costs;
    int ahead = 0;

    for (int i = 1; i <= n; ++i) {
        if (i == k) continue;
        bool lead = (a[i] > b) || (a[i] == b && i < k);
        if (!lead) continue;
        ++ahead;
        if (a[i] >= mx) continue;  // 无人能胜他，无法压低
        int cost;
        if (a[i] > b) cost = (i < k) ? (a[i] - b + 1) : (a[i] - b);
        else cost = 1;  // 同功力且靠左，压到 b-1
        costs.push_back(cost);
    }

    sort(costs.begin(), costs.end());
    for (int c : costs) {
        if (m >= c) { m -= c; --ahead; }
        else break;
    }
    cout << ahead + 1 << "\n";
    return 0;
}
