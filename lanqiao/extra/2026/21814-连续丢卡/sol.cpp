// 蓝桥 21814 连续丢卡（2026 国赛 Python A 组 F）
// 丢失 a..a+L-1，丢失和 D=T_n-S。由 D-L(L-1)/2 被 L 整除得 a，且 1<=a、a+L-1<=n。
// 可行 n 只有 O(L) 宽：下界 T_n>=S+L(L+1)/2，上界 n<=(2L-1+sqrt(1+8S))/2，窗口内逐一判定。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 i128;
static const ll MOD = 998244353;

static ll isqrt_u64(unsigned long long v) {
    if (!v) return 0;
    ll r = (ll)sqrtl((long double)v);
    while ((i128)(r + 1) * (r + 1) <= (i128)v) ++r;
    while (r > 0 && (i128)r * r > (i128)v) --r;
    return r;
}
static i128 tri(ll n) { return (i128)n * (n + 1) / 2; }

int main() {
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        unsigned long long S; ll L;
        cin >> S >> L;
        // 下界：最小的 n 使 n(n+1)/2 >= S + L(L+1)/2
        unsigned long long target = S + (unsigned long long)L * (L + 1) / 2;
        ll n0 = isqrt_u64(1 + 8 * target);
        n0 = (n0 - 1) / 2;
        while (tri(n0) < (i128)target) ++n0;
        while (n0 > 0 && tri(n0 - 1) >= (i128)target) --n0;
        // 上界
        ll n1 = (2 * L - 1 + isqrt_u64(1 + 8 * S)) / 2;

        i128 ans = 0;
        for (ll n = n0; n <= n1; ++n) {
            i128 D = tri(n) - (i128)S;
            i128 rem = D - (i128)L * (L - 1) / 2;
            if (rem % L != 0) continue;
            i128 a = rem / L;
            if (a >= 1 && a + L - 1 <= (i128)n) ans += n;
        }
        cout << (ll)(ans % MOD) << "\n";
    }
    return 0;
}
