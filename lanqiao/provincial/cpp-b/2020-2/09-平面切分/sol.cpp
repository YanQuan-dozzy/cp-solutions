// 蓝桥杯 2020 省赛 B 组（第二场）I · 平面切分
//
// 题意：N 条直线 y = A_i x + B_i，求把平面分成多少块。
//
// 做法：逐条加入直线。一条新直线被已有的 k 条直线切成若干段，若它与已有直线有 t 个不同的
//   交点，就把新直线分成 t + 1 段，每段把一个已有区域一分为二，所以区域数增加 t + 1。
//   初始区域数为 1（没有直线时整个平面算 1 块）。
//
// 三个必须处理的细节：
//   1. 完全重合的直线要去重（A、B 都相同），它对区域没有贡献；
//   2. 平行直线（A 相同、B 不同）没有交点，交集为空；
//   3. 多条直线交于同一点时，这个交点只能算一次 —— 用 set 对交点去重。
//
// 交点坐标必须用分数精确表示，不能用 double：A、B 到 1e5 时交点数值差异会小于 double 精度，
// 导致「同一交点」被误判成不同点。交点 x = (B_j - B_i) / (A_i - A_j)，约分后存 (分子, 分母)。
//
// 复杂度 O(N^2 log N)，N <= 1000。
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using Frac = pair<ll, ll>;          // 既约分数 num/den，den > 0

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    vector<pair<ll, ll>> lines;
    set<pair<ll, ll>> seen;
    for (int i = 0; i < n; ++i) {
        ll a, b;
        scanf("%lld %lld", &a, &b);
        if (seen.insert({a, b}).second) lines.push_back({a, b});
    }

    long long regions = 1;
    for (size_t i = 0; i < lines.size(); ++i) {
        set<Frac> pts;
        for (size_t j = 0; j < i; ++j) {
            if (lines[i].first == lines[j].first) continue;      // 平行，无交点
            ll num = lines[j].second - lines[i].second;
            ll den = lines[i].first - lines[j].first;
            if (den < 0) { num = -num; den = -den; }
            ll g = __gcd(abs(num), den);
            pts.insert({num / g, den / g});
        }
        regions += 1 + (long long)pts.size();
    }
    printf("%lld\n", regions);
    return 0;
}
