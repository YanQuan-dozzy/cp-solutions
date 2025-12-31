// 蓝桥杯 2021 国赛 C/C++ A 组 · J · 积木
// 题意：给定每个方格的积木层数，依次输出水位 1..H 时被水淹的积木总数。
// 做法：水位 h 时每格贡献 min(层数, h)。把正层数排序并记前缀和，
// 对每个 h 二分 upper_bound：≤h 的格子按实际层数计入，其余按 h 计入。
// 复杂度 O(nm log(nm) + H log(nm))；答案用 long long。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<long long> h;
    for (int i = 0; i < n * m; ++i) {
        long long x;
        cin >> x;
        if (x > 0) h.push_back(x);
    }
    sort(h.begin(), h.end());
    int cnt = h.size();
    vector<long long> pref(cnt + 1, 0);
    for (int i = 0; i < cnt; ++i) pref[i + 1] = pref[i] + h[i];

    int H;
    cin >> H;
    for (long long level = 1; level <= H; ++level) {
        int p = upper_bound(h.begin(), h.end(), level) - h.begin();
        long long ans = pref[p] + level * (cnt - p);
        cout << ans << "\n";
    }
    return 0;
}
