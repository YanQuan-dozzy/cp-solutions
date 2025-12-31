// 蓝桥杯 2025 国赛 C/C++ C 组 · F · 宗门大比
// 洛谷 P12881  https://www.luogu.com.cn/problem/P12881
// 题意：安排 m 次切磋（强者胜、弱者功力减 1，平局不变），使第 k 名弟子最终排名尽量靠前。
// 做法：高于小蓝的对手，把其功力降到与小蓝持平所需次数为 a_i - a_k；按代价从小到大用切磋次数
//       优先中和最省力的对手。排名 = 1 + 仍高于小蓝的人数 + 同功力且站位靠左的人数。
// 复杂度 O(n log n)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;
    vector<int> a(n);
    for (int &x : a) cin >> x;

    int x = a[k - 1];
    vector<int> cost;
    for (int i = 0; i < n; ++i) {
        if (a[i] > x) cost.push_back(a[i] - x);
    }
    sort(cost.begin(), cost.end());

    int rem = (int)cost.size();
    for (int c : cost) {
        if (m >= c) { m -= c; --rem; }
        else break;
    }

    long long tieLeft = 0;
    for (int i = 0; i < k - 1; ++i) {
        if (a[i] == x) ++tieLeft;
    }

    cout << 1 + rem + tieLeft << "\n";
    return 0;
}
