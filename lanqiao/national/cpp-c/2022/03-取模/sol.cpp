// 蓝桥杯 2022 国赛 C/C++ C 组 · C · 取模
// 题意：判断是否存在 1≤x<y≤m 使 n mod x = n mod y。
// 思路：若余数两两不同，则 n mod i 只能依次为 0,1,...,i-1，等价于 i | (n+1) 对所有 i≤m 成立，
//       即 lcm(1..m) | (n+1)。预处理 lcm 前缀（超过 10^9+1 即停止），整除则 No，否则 Yes。
// 复杂度：预处理 O(1)，每组询问 O(1)。
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll LIM = 1000000001LL;
vector<ll> lc;

ll gcd(ll a, ll b) { while (b) { ll t = a % b; a = b; b = t; } return a; }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    lc.push_back(1);  // lc[0] 留空，下标从 1 开始：lc[k] = lcm(1..k)
    ll cur = 1;
    for (int i = 1; ; ++i) {
        ll g = gcd(cur, i);
        ll nxt = cur / g;
        if (nxt > LIM / i) break;
        nxt *= i;
        if (nxt > LIM) break;
        lc.push_back(nxt);
        cur = nxt;
    }

    int T;
    cin >> T;
    while (T--) {
        ll n, m;
        cin >> n >> m;
        if (m >= (ll)lc.size()) { cout << "Yes\n"; continue; }
        if ((n + 1) % lc[m] == 0) cout << "No\n";
        else cout << "Yes\n";
    }
    return 0;
}
