#include <bits/stdc++.h>
using namespace std;
static const int MOD = 998244353;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n;
        cin >> n;
        vector<int> a(n), indeg(n, 0);
        vector<vector<int>> ch(n);
        for (int i = 0; i < n; ++i) {
            cin >> a[i]; --a[i];
            indeg[a[i]]++;
            ch[a[i]].push_back(i);
        }
        // 剥叶子：叶子（入度0）先出队，保证孩子先于父亲
        vector<int> order; order.reserve(n);
        {
            queue<int> q;
            for (int i = 0; i < n; ++i) if (indeg[i] == 0) q.push(i);
            while (!q.empty()) {
                int u = q.front(); q.pop();
                order.push_back(u);
                int v = a[u];
                if (--indeg[v] == 0) q.push(v);
            }
        }
        vector<char> onCycle(n, 1);
        for (int u : order) onCycle[u] = 0;

        // S[u][q] = 子树 u 中 b(u)=r 对满足 a[r]=q 的方案求和
        vector<vector<int>> S(n);
        vector<int> F(n);
        for (int u : order) {
            for (int q = 0; q < n; ++q) F[q] = 1;
            for (int c : ch[u]) {
                const vector<int>& sc = S[c];
                for (int q = 0; q < n; ++q)
                    F[q] = (int)((long long)F[q] * sc[q] % MOD);
            }
            vector<int> Su(n, 0);
            for (int r = 0; r < n; ++r) {
                int q = a[r];
                int v = Su[q] + F[r];
                if (v >= MOD) v -= MOD;
                Su[q] = v;
            }
            S[u] = move(Su);
        }

        // 找所有环
        vector<char> vis(n, 0);
        vector<vector<int>> cycles;
        vector<int> pos(n, 0);
        for (int i = 0; i < n; ++i) {
            if (onCycle[i] && !vis[i]) {
                vector<int> cyc; int u = i;
                while (!vis[u]) {
                    vis[u] = 1;
                    pos[u] = (int)cyc.size();
                    cyc.push_back(u);
                    u = a[u];
                }
                cycles.push_back(move(cyc));
            }
        }

        long long ans = 1;
        int nc = (int)cycles.size();
        for (int ci = 0; ci < nc; ++ci) {
            const vector<int>& cyc = cycles[ci];
            int L = (int)cyc.size();
            long long W = 0;
            for (int dj = 0; dj < nc; ++dj) {
                const vector<int>& dc = cycles[dj];
                int M = (int)dc.size();
                if (L % M) continue;                 // 环长必须整除
                for (int t : dc) {                   // 枚举 c0 的像
                    int base = pos[t];
                    long long ways = 1;
                    for (int j = 0; j < L; ++j) {
                        int cj = cyc[j];
                        int tj = dc[(base + j) % M]; // b(c_j) 被唯一确定
                        for (int k : ch[cj]) {
                            if (onCycle[k]) continue; // 排除环上前驱
                            ways = ways * S[k][tj] % MOD;
                        }
                    }
                    W += ways;
                    if (W >= MOD) W -= MOD;
                }
            }
            ans = ans * (W % MOD) % MOD;
        }
        cout << ans % MOD << '\n';
    }
    return 0;
}
