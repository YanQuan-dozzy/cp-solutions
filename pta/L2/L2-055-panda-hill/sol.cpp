#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    vector<pair<int,int>> ev;      // (时间点, 变化量)
    ev.reserve(2 * n);
    for (int i = 0; i < n; ++i) {
        int h1, m1, s1, h2, m2, s2;
        scanf("%d:%d:%d %d:%d:%d", &h1, &m1, &s1, &h2, &m2, &s2);
        int st = h1 * 3600 + m1 * 60 + s1;
        int en = h2 * 3600 + m2 * 60 + s2;
        // 闭区间 [st, en] 等价于半开区间 [st, en+1)
        ev.push_back({st, +1});
        ev.push_back({en + 1, -1});
    }

    // 同一时刻先处理结束(-1)再处理开始(+1)
    sort(ev.begin(), ev.end(), [](const pair<int,int>& x, const pair<int,int>& y) {
        if (x.first != y.first) return x.first < y.first;
        return x.second < y.second;          // -1 排在 +1 前面
    });

    int cur = 0, ans = 0;
    for (auto& e : ev) {
        cur += e.second;
        ans = max(ans, cur);
    }
    printf("%d\n", ans);
    return 0;
}
