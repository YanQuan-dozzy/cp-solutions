// 合并小球（2024 蓝桥杯国赛 研究生组 J / Java A 组 J，洛谷 P12293）
// 算法：
//   1) 合并方向是「左并入右、位置取右」，且合并后新球每秒仍独立地以 1/2 右移，与右簇原本的
//      运动同分布。于是可把第 i 个球看成一列独立的惰性游走 S_i(t)=x_i+Bin(t,1/2)：
//      簇 [l,r] 的位置轨迹恒等于 S_r，两个相邻簇是否合并只取决于两簇代表球的两列游走。
//   2) 两球合并概率 f(d,r)（间距 d、右球距 T 还有 r 步）：消去「两球都不动」的自环后，每步
//      等概率取「间距-1」「间距+1 且 r-1」「r-1」，故
//          3f(d,r) = f(d-1,r) + f(d+1,r-1) + f(d,r-1),  f(0,r)=1, f(d,0)=0
//   3) 挤压引理：S_l 与 S_r 相遇时 l..r 之间的簇被挤到同一位置（说明早已合并），故
//      G(l,r) := P(l..r 全在同一簇) = f(x_r-x_l, T-x_r)，与中间的球无关。
//   4) 块是极大区间，容斥得 P([l,r] 恰为一个簇)
//          = G(l,r) - G(l-1,r) - G(l,r+1) + G(l-1,r+1)
//   5) 按期望线性性 E = Σ_{l<=r} (Π_{i=l..r} y_i) · P([l,r] 恰为一个簇)
// 复杂度 O(T^2 + n^2) 时间、O(T^2) 空间。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 998244353;

static ll pw(ll b, ll e) {
    ll r = 1;
    b %= MOD;
    while (e) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    int n, T;
    if (scanf("%d %d", &n, &T) != 2) return 0;
    vector<int> x(n);
    vector<ll> y(n);
    for (int i = 0; i < n; i++) {
        int xi;
        long long yi;
        if (scanf("%d %lld", &xi, &yi) != 2) return 0;
        x[i] = xi;
        y[i] = yi % MOD;
    }

    // f[d][r]：间距 d、右球距 T 还有 r 步时的合并概率
    const int M = 2 * T + 6;
    vector<vector<ll>> f(M, vector<ll>(M, 0));
    for (int r = 0; r < M; r++) f[0][r] = 1;          // 间距为 0 即已合并
    ll inv3 = pw(3, MOD - 2);
    for (int r = 1; r < M; r++)
        for (int d = 1; d + 1 < M; d++) {
            ll v = (f[d - 1][r] + f[d + 1][r - 1] + f[d][r - 1]) % MOD;
            f[d][r] = v * inv3 % MOD;
        }

    // G(l,r)：l..r 全在同一簇的概率；越界为 0，单点（l==r）为 1
    auto G = [&](int l, int r) -> ll {
        if (l < 0 || r >= n || l > r) return 0;
        if (l == r) return 1;
        int d = x[r] - x[l], rem = T - x[r];
        if (d >= M || rem >= M) return 0;
        return f[d][rem];
    };

    ll ans = 0;
    for (int l = 0; l < n; l++) {
        ll prod = 1;                                   // Π y_{l..r}，边扫边乘
        for (int r = l; r < n; r++) {
            prod = prod * y[r] % MOD;
            ll pb = (G(l, r) - G(l - 1, r) - G(l, r + 1) + G(l - 1, r + 1)) % MOD;
            pb = (pb + 2 * MOD) % MOD;                 // 容斥结果落在 (-2MOD, 2MOD)
            ans = (ans + pb * prod) % MOD;
        }
    }
    printf("%lld\n", ans % MOD);
    return 0;
}
