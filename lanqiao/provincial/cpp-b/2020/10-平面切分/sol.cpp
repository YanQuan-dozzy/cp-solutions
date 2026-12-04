#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 平面切分：每加入一条直线，若它与已有直线有 k 个不同交点，就新增 k+1 个区域
// 交点用分数 (p/q, r/q) 精确表示，避免浮点误差导致同一点被判成多个
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<pair<ll, ll>> lines(n);
    for (auto &l : lines) cin >> l.first >> l.second;   // y = a*x + b
    sort(lines.begin(), lines.end());
    lines.erase(unique(lines.begin(), lines.end()), lines.end());   // 重合直线只算一条

    long long parts = 1;   // 没有直线时整个平面算 1 个区域
    for (size_t i = 0; i < lines.size(); ++i) {
        set<array<ll, 3>> pts;   // 归一化后的交点 (p, r, q)
        for (size_t j = 0; j < i; ++j) {
            ll q = lines[i].first - lines[j].first;   // a_i - a_j
            if (q == 0) continue;                     // 平行，无交点
            ll p = lines[j].second - lines[i].second; // b_j - b_i
            ll r = lines[i].first * p + lines[i].second * q;   // y 的分子
            if (q < 0) { p = -p; r = -r; q = -q; }    // 分母统一为正
            ll g = __gcd(abs(p), abs(q));
            g = __gcd(g, abs(r));
            if (g == 0) g = 1;
            pts.insert({p / g, r / g, q / g});
        }
        parts += (long long)pts.size() + 1;   // k 个不同交点 -> 新增 k+1 个区域
    }
    cout << parts << '\n';
    return 0;
}
