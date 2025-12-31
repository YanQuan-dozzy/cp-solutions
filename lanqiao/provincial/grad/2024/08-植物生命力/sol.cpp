// 蓝桥杯 2024 省赛 研究生组 · H · 植物生命力
//
// 题意：n 个结点、以 s 为根的树，a_i 互不相同且 <= n。对每个 i 统计其子树中同时满足
//       a_j < a_i 且 a_i % a_j != 0 的结点个数，求所有 i 的答案之和。
// 做法：答案 = Σ (子树内值更小的个数 - 子树内「值是 a_i 的真因子」的个数)。
//   1) 更小：按 a 从小到大把结点插进 Euler 序上的树状数组，插入前查一次子树区间和；
//   2) 真因子：值互不相同 => 值 v 唯一对应结点 pos[v]，枚举 a_i 的真因子 d（SPF 分解后
//      生成），检查 pos[d] 是否落在子树区间内。
// 复杂度：O(n log n + n * d(a))，Euler 序用迭代 DFS（链深 2e5 也不会爆栈）
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, root_;
    if (scanf("%d %d", &n, &root_) != 2) return 0;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) scanf("%d", &a[i]);

    vector<int> head(n + 1, -1), nxt(2 * n), to(2 * n);
    int ec = 0;
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        scanf("%d %d", &u, &v);
        to[ec] = v; nxt[ec] = head[u]; head[u] = ec++;
        to[ec] = u; nxt[ec] = head[v]; head[v] = ec++;
    }

    // 迭代 DFS 求 Euler 序
    vector<int> tin(n + 1, 0), tout(n + 1, 0), par(n + 1, 0), cur(n + 1, -1);
    int timer = 0;
    vector<int> st;
    st.reserve(n);
    tin[root_] = ++timer;
    cur[root_] = head[root_];
    st.push_back(root_);
    while (!st.empty()) {
        int u = st.back();
        int& e = cur[u];
        while (e != -1 && to[e] == par[u]) e = nxt[e];
        if (e == -1) {
            tout[u] = timer;
            st.pop_back();
        } else {
            int v = to[e];
            e = nxt[e];
            par[v] = u;
            tin[v] = ++timer;
            cur[v] = head[v];
            st.push_back(v);
        }
    }

    int maxv = 0;
    for (int i = 1; i <= n; ++i) maxv = max(maxv, a[i]);
    vector<int> pos(maxv + 1, 0);
    for (int i = 1; i <= n; ++i) pos[a[i]] = i;

    vector<int> spf(maxv + 1, 0);
    for (int i = 2; i <= maxv; ++i) {
        if (!spf[i]) {
            for (long long j = i; j <= maxv; j += i)
                if (!spf[j]) spf[j] = (int)i;
        }
    }

    vector<int> ord(n);
    iota(ord.begin(), ord.end(), 1);
    sort(ord.begin(), ord.end(), [&](int p, int q) { return a[p] < a[q]; });

    vector<int> bit(n + 1, 0);
    auto upd = [&](int i) { for (; i <= n; i += i & -i) ++bit[i]; };
    auto qry = [&](int i) { int s = 0; for (; i > 0; i -= i & -i) s += bit[i]; return s; };

    static int divs[512];
    long long ans = 0;
    for (int idx = 0; idx < n; ++idx) {
        int u = ord[idx];
        long long lessCnt = qry(tout[u]) - qry(tin[u] - 1);

        int val = a[u], dn = 1, t = val;
        divs[0] = 1;
        while (t > 1) {
            int p = spf[t], e = 0;
            while (t % p == 0) { t /= p; ++e; }
            int base = dn, pw = 1;
            for (int k = 1; k <= e; ++k) {
                pw *= p;
                for (int i = 0; i < base; ++i) divs[dn++] = divs[i] * pw;
            }
        }
        long long divCnt = 0;
        for (int i = 0; i < dn; ++i) {
            int d = divs[i];
            if (d >= val || d > maxv) continue;
            int w = pos[d];
            if (w && tin[w] >= tin[u] && tin[w] <= tout[u]) ++divCnt;
        }
        ans += lessCnt - divCnt;
        upd(tin[u]);
    }
    printf("%lld\n", ans);
    return 0;
}
