// 蓝桥杯 2023 国赛 C/C++ A 组 · I · 树上的路径
// 边权均为 1 的树，求所有距离落在 [L,R] 内的点对路径长度之和。
// 点分治：在重心 c 处，收集组件内各点到 c 的距离列表 all（含 c 自己的 0），
// 用“整表计数 - 各子树内计数”的方式统计经过 c 的合法点对，避免重复；
// 再对各子组件递归。距离列表排序后双指针 + 前缀和，O(size log size) 一层，
// 总 O(n log² n)。n≤1e6，答案用 64 位整数；大小/收集用迭代遍历防爆栈。
#include <bits/stdc++.h>
using namespace std;

int n, L, R;
vector<vector<int>> adj;
vector<char> removed;
vector<int> siz, par;

// 统计距离列表 d 中，满足 L≤a+b≤R 的无序点对距离之和
long long calc(vector<int> &d) {
    int m = (int)d.size();
    if (m < 2) return 0;
    sort(d.begin(), d.end());
    vector<long long> pref(m + 1, 0);
    for (int i = 0; i < m; ++i) pref[i + 1] = pref[i] + d[i];

    auto sumLE = [&](int X) -> long long {
        long long res = 0;
        int j = m - 1;
        for (int i = 0; i < m; ++i) {
            while (j > i && d[i] + d[j] > X) --j;
            if (j <= i) break;
            res += (long long)(j - i) * d[i] + (pref[j + 1] - pref[i + 1]);
        }
        return res;
    };
    return sumLE(R) - sumLE(L - 1);
}

// 迭代求组件内子树大小，par 记录父亲
void getSize(int root) {
    vector<int> order;
    stack<pair<int, int>> st;
    st.push({root, -1});
    while (!st.empty()) {
        auto [u, p] = st.top();
        st.pop();
        par[u] = p;
        order.push_back(u);
        for (int v : adj[u]) {
            if (v != p && !removed[v]) st.push({v, u});
        }
    }
    for (int i = (int)order.size() - 1; i >= 0; --i) {
        int u = order[i];
        siz[u] = 1;
        if (par[u] != -1) siz[par[u]] += siz[u];
    }
}

int findCentroid(int root, int total) {
    int u = root, p = -1;
    while (true) {
        int heavy = -1;
        for (int v : adj[u]) {
            if (v != p && !removed[v] && siz[v] > total / 2) {
                heavy = v;
                break;
            }
        }
        if (heavy == -1) return u;
        p = u;
        u = heavy;
    }
}

// 迭代收集从 u 出发、到重心距离为 startD 的所有距离
void collect(int u, int p, int startD, vector<int> &out) {
    stack<int> nodeSt, parSt, dSt;
    nodeSt.push(u);
    parSt.push(p);
    dSt.push(startD);
    out.push_back(startD);
    while (!nodeSt.empty()) {
        int x = nodeSt.top(); nodeSt.pop();
        int fa = parSt.top(); parSt.pop();
        int dd = dSt.top(); dSt.pop();
        for (int v : adj[x]) {
            if (v != fa && !removed[v]) {
                out.push_back(dd + 1);
                nodeSt.push(v);
                parSt.push(x);
                dSt.push(dd + 1);
            }
        }
    }
}

long long ans = 0;

void decompose(int root) {
    getSize(root);
    int total = siz[root];
    int c = findCentroid(root, total);

    vector<int> all;
    all.push_back(0);
    vector<vector<int>> branches;

    for (int v : adj[c]) {
        if (removed[v]) continue;
        vector<int> branch;
        collect(v, c, 1, branch);
        branches.push_back(move(branch));
    }
    for (auto &b : branches) {
        for (int x : b) all.push_back(x);
    }

    ans += calc(all);
    for (auto &b : branches) ans -= calc(b);

    removed[c] = true;
    for (int v : adj[c]) {
        if (!removed[v]) decompose(v);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> L >> R;
    adj.assign(n + 1, {});
    removed.assign(n + 1, false);
    siz.assign(n + 1, 0);
    par.assign(n + 1, -1);

    for (int i = 2; i <= n; ++i) {
        int f;
        cin >> f;
        adj[f].push_back(i);
        adj[i].push_back(f);
    }

    decompose(1);
    cout << ans << "\n";
    return 0;
}
