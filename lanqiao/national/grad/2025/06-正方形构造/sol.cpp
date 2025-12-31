// 蓝桥杯 2025 国赛 研究生组 · F · 正方形构造
// 题意：统计有序四元组 (i,j,p,q) 互异，使四点 (0,0)、(-a_i,a_j)、(a_p,a_q)、
//       (a_p-a_i,a_j+a_q) 构成正方形，答案 mod 1e9+7。
// 推导：记 OP=(-ai,aj)、OQ=(ap,aq)。正方形要求两邻边等长且垂直，
//       即 ai·ap=aj·aq 且 ai^2+aj^2=ap^2+aq^2；正整数解恰为 ap=aj、aq=ai。
// 计数：设 cnt[v] 为值 v 的出现次数。x!=y 时贡献 cnt[x]cnt[y](cnt[y]-1)(cnt[x]-1)；
//       x=y 时为 cnt[x](cnt[x]-1)(cnt[x]-2)(cnt[x]-3)。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 1000000007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    const int MAXV = 1001;
    vector<ll> cnt(MAXV, 0);
    for (int i = 0; i < n; ++i) { int x; cin >> x; ++cnt[x]; }

    ll ans = 0;
    for (int x = 1; x < MAXV; ++x) {
        if (cnt[x] >= 4) {
            ll c = cnt[x];
            ans = (ans + c * (c - 1) % MOD * (c - 2) % MOD * (c - 3) % MOD) % MOD;
        }
        for (int y = x + 1; y < MAXV; ++y) {
            if (cnt[x] && cnt[y]) {
                ll add = cnt[x] * cnt[y] % MOD;
                add = add * (cnt[y] - 1) % MOD;
                add = add * (cnt[x] - 1) % MOD;
                add = add * 2 % MOD;  // (x,y) 与 (y,x) 两种有序取向
                ans = (ans + add) % MOD;
            }
        }
    }
    cout << ans << "\n";
    return 0;
}
