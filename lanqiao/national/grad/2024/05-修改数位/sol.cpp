// 蓝桥杯 2024 国赛 研究生组 · E · 修改数位
// 枚举每个长度为 10 的连续窗口，把窗口内数字重排成 0~9 的排列，花费为各数位差值绝对值之和。
// 同一窗口内按原数字升序匹配目标 0~9 升序，由排序不等式得最小 L1 花费；
// 含首位的窗口额外限制首位不能为 0。复杂度 O(n · 10 log 10)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string m;
    cin >> m;
    int n = (int)m.size();

    int ans = INT_MAX;

    for (int i = 0; i + 10 <= n; ++i) {
        vector<int> d(10);
        for (int j = 0; j < 10; ++j) d[j] = m[i + j] - '0';

        // 普通窗口：排序后与 0..9 一一匹配
        vector<int> b = d;
        sort(b.begin(), b.end());
        int cost = 0;
        for (int j = 0; j < 10; ++j) cost += abs(b[j] - j);

        // 含首位：首位（窗口内下标 0）目标不能为 0，单独枚举其目标 t=1..9
        if (i == 0) {
            cost = INT_MAX;
            for (int t = 1; t <= 9; ++t) {
                vector<int> rest;
                for (int j = 1; j < 10; ++j) rest.push_back(d[j]);
                sort(rest.begin(), rest.end());
                vector<int> targets;
                for (int x = 0; x <= 9; ++x) if (x != t) targets.push_back(x);
                int c = abs(d[0] - t);
                for (int j = 0; j < 9; ++j) c += abs(rest[j] - targets[j]);
                cost = min(cost, c);
            }
        }
        ans = min(ans, cost);
    }

    cout << ans << "\n";
    return 0;
}
