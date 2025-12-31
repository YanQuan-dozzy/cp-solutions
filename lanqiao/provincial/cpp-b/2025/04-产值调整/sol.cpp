// 蓝桥杯 2025 省赛 C/C++ B 组 · D · 产值调整
// 每轮 (A,B,C) -> (⌊(B+C)/2⌋, ⌊(A+C)/2⌋, ⌊(A+B)/2⌋)。
// 设三数为 x≤y≤z，新三数正是 (x+y)/2、(x+z)/2、(y+z)/2，极差恰好减半（向下取整只更小），
// 故 31 轮后极差 ≤1，再至多 2 轮必落到 (m,m,m) 并保持不变，模拟 min(K,40) 轮即可。
// 复杂度 O(T·log max(A,B,C))。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    cin >> T;
    while (T--) {
        ll a, b, c, k;
        cin >> a >> b >> c >> k;
        if (k > 40) k = 40;
        while (k--) {
            ll na = (b + c) / 2;
            ll nb = (a + c) / 2;
            ll nc = (a + b) / 2;
            a = na; b = nb; c = nc;
        }
        cout << a << ' ' << b << ' ' << c << '\n';
    }
    return 0;
}
