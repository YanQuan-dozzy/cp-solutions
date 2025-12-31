// 蓝桥杯 2025 国赛 C/C++ B 组 · J · 涂格子
// 题意：n×m 黑白涂色，每个同色连通块都是矩形；给定 k 个格子的强制颜色，求方案数 mod 998244353。
// 做法：合法涂色均可表示为 color(x,y)=R_x xor C_y（行位与列位异或）。约束 R_x xor C_y = c
//       转化为二分图带异或权的并查集；出现矛盾则无解。每个连通分量有一个自由位，
//       未出现过的行/列各为自由位；整体取反所有行位/列位颜色不变，故总自由位减 1。
//       答案 = 2^(n+m-nx-ny+comp-1)。
// 复杂度：O(k log k) 离散化 + 并查集近 O(k)。
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;

struct DSU {
    vector<int> parent, xr;
    DSU(int n) : parent(n), xr(n, 0) { iota(parent.begin(), parent.end(), 0); }
    int find(int x) {
        if (parent[x] == x) return x;
        int root = find(parent[x]);
        xr[x] ^= xr[parent[x]];
        parent[x] = root;
        return root;
    }
    // 约束 a xor b = c；返回 false 表示矛盾
    bool unite(int a, int b, int c) {
        int ra = find(a), rb = find(b);
        int pa = xr[a], pb = xr[b];
        if (ra == rb) return (pa ^ pb) == c;
        parent[ra] = rb;
        xr[ra] = pa ^ pb ^ c;
        return true;
    }
};

long long qpow(long long a, long long b) {
    long long res = 1;
    while (b) {
        if (b & 1) res = res * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long n, m;
    int k;
    cin >> n >> m >> k;

    vector<long long> vx, vy;
    vector<array<long long, 3>> cons(k);
    for (int i = 0; i < k; ++i) {
        long long x, y, c;
        cin >> x >> y >> c;
        cons[i] = {x, y, c};
        vx.push_back(x);
        vy.push_back(y);
    }
    sort(vx.begin(), vx.end());
    vx.erase(unique(vx.begin(), vx.end()), vx.end());
    sort(vy.begin(), vy.end());
    vy.erase(unique(vy.begin(), vy.end()), vy.end());

    int nx = vx.size(), ny = vy.size();
    DSU dsu(nx + ny);
    auto idX = [&](long long x) {
        return lower_bound(vx.begin(), vx.end(), x) - vx.begin();
    };
    auto idY = [&](long long y) {
        return nx + (lower_bound(vy.begin(), vy.end(), y) - vy.begin());
    };

    for (auto &e : cons) {
        if (!dsu.unite(idX(e[0]), idY(e[1]), (int)e[2])) {
            cout << 0 << "\n";
            return 0;
        }
    }

    int comp = 0;
    for (int i = 0; i < nx + ny; ++i)
        if (dsu.find(i) == i) ++comp;

    long long exp = n + m - nx - ny + comp - 1;
    cout << qpow(2, exp) << "\n";
    return 0;
}
