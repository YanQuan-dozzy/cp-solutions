// 数恰好 N 个内部结点的红黑树个数, mod 1e9+7
// 思路: 按黑高 B 分层 (B = 根到 NULL 路径上的黑结点数, 含根含 NULL)
//   f[h][n] : B = h、n 个内部结点的子树数 (根色任意, h=1 时含 NULL 空树)
//   h = 1   : NULL 树 1 种; 单个红结点 1 种 (其孩子为黑色 NULL)
//   h >= 2  : 黑根 b[h][n] = sum_{i+j=n-1} f[h-1][i] * f[h-1][j]
//             红根 r[h][n] = sum_{i+j=n-1} b[h][i]   * b[h][j]   (红根孩子必黑, B 不变)
//             f[h] = b[h] + r[h]
//   整树根必黑 => 答案 = sum_{h>=2} b[h][N]
// 复杂度 O(N^2 * logN)
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<ll> f(n + 1, 0);
    f[0] = 1;              // NULL 空子树 (B = 1)
    if (n >= 1) f[1] = 1;  // 单个红结点 (孩子是 NULL, B = 1)
    ll ans = 0;
    while (true) {
        vector<ll> A(n + 1, 0);   // 当前黑高下"黑根"子树的计数
        bool any = false;
        for (int m = 1; m <= n; ++m) {
            ll s = 0;
            for (int i = 0; i < m; ++i)
                s = (s + f[i] * f[m - 1 - i]) % MOD;
            A[m] = s;
            if (s) any = true;
        }
        if (!any) break;          // 该黑高已需超过 n 个结点, 更高必为 0
        ans = (ans + A[n]) % MOD; // 累加根为黑、整树恰 n 结点的方案
        vector<ll> nf(n + 1, 0);  // f[h] = A[h] + R[h], R = A 卷 A
        for (int m = 1; m <= n; ++m) {
            ll s = 0;
            for (int i = 1; i < m; ++i)
                s = (s + A[i] * A[m - 1 - i]) % MOD;
            nf[m] = (A[m] + s) % MOD;
        }
        f.swap(nf);
    }
    printf("%lld\n", ans);
    return 0;
}
