#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 998244353;

// 暴力对拍：正向枚举所有合法游戏情况。
// 每轮任选一个尚未被污染的小镇 x，污染 x 的整棵子树；选到根即结束。
// 只有 n 较小时可用（游戏数可达阶乘级）。

int n;
vector<int> par_, sz;
vector<ll> c;
vector<int> sub;   // 子树点集掩码（第 i 位对应小镇 i+1）
ll ans = 0;

void dfs(int polluted, int day, ll prod) {
    for (int x = 1; x <= n; ++x) {
        if ((polluted >> (x - 1)) & 1) continue;      // x 已被污染
        int np = polluted | sub[x];
        ll nprod = prod * [&] {
            ll r = 1, b = c[day] % MOD, e = sz[x];
            while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
            return r;
        }() % MOD;
        if (x == 1) {
            ans += nprod;
            if (ans >= MOD) ans -= MOD;
        } else {
            dfs(np, day + 1, nprod);
        }
    }
}

int main(int argc, char** argv) {
    FILE* fin = stdin;
    if (argc > 1) {
        fin = fopen(argv[1], "r");
        if (!fin) { fprintf(stderr, "cannot open input\n"); return 1; }
    }
    if (fscanf(fin, "%d", &n) != 1) return 0;
    par_.assign(n + 1, 0);
    for (int i = 2; i <= n; ++i) { if (fscanf(fin, "%d", &par_[i]) != 1) return 0; }
    c.assign(n + 1, 0);
    for (int i = 1; i <= n; ++i) { if (fscanf(fin, "%lld", &c[i]) != 1) return 0; }
    if (fin != stdin) fclose(fin);

    sz.assign(n + 1, 1);
    for (int i = n; i >= 2; --i) sz[par_[i]] += sz[i];
    sub.assign(n + 1, 0);
    for (int i = n; i >= 1; --i) {
        int m = 1 << (i - 1);
        for (int v = 2; v <= n; ++v) if (par_[v] == i) m |= sub[v];
        sub[i] = m;
    }

    dfs(0, 1, 1);
    printf("%lld\n", ans % MOD);
    return 0;
}
