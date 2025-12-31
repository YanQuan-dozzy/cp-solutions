// 蓝桥杯 2026 省赛 研究生组 · K · 连续打卡
//
// 题意：给若干 YYYY-MM-DD 打卡日期（可能乱序、重复），求最长连续打卡天数。
// 做法：把日期转成「距 1970-01-01 的天数」编号（Howard Hinnant 的 days_from_civil），
//       排序去重后数最长连续段。
// 复杂度：O(N log N)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

// 公历 -> 天数编号（1970-01-01 为 0），对任意 y>=1 单调且相邻日期差 1
static ll daysFromCivil(ll y, int m, int d) {
    y -= (m <= 2);
    ll era = (y >= 0 ? y : y - 399) / 400;
    unsigned yoe = (unsigned)(y - era * 400);
    unsigned doy = (153u * (m + (m > 2 ? -3 : 9)) + 2u) / 5u + (unsigned)d - 1;
    unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + (ll)doe - 719468;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<ll> v(n);
    for (int i = 0; i < n; ++i) {
        int y, m, d;
        scanf("%d-%d-%d", &y, &m, &d);
        v[i] = daysFromCivil(y, m, d);
    }
    sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());
    int best = 1, cur = 1;
    for (size_t i = 1; i < v.size(); ++i) {
        if (v[i] == v[i - 1] + 1) ++cur;
        else cur = 1;
        best = max(best, cur);
    }
    printf("%d\n", best);
    return 0;
}
