// 蓝桥杯 2022 省赛 C/C++ A 组 J · 推导部分和
//
// 题意：已知 M 个区间和 [l,r] = S，回答 Q 个区间和查询，无法确定则输出 UNKNOWN。
// 做法：前缀和建模，令 pre[0..N]，区间和 = pre[r] - pre[l-1]，即一条带权边。
//       同一条带权连通块内的任意两点差值都可由已知数据推出（逐边累加，图是树/带环但无矛盾），
//       所以对每个连通块从任一点出发 BFS 求出「相对差值」d[v] = pre[v] - pre[root]，
//       查询 [l,r] 若能答就是 d[r] - d[l-1]。连通性用 BFS 的编号 comp 判断。
// 复杂度：O((N + M + Q) * α)，此处为 O(N + M + Q)。
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MAXN = 100005;
vector<pair<int, ll>> adj[MAXN];
ll d[MAXN];
int comp[MAXN];

int main() {
    int N, M, Q;
    scanf("%d %d %d", &N, &M, &Q);
    for (int i = 0; i < M; ++i) {
        int l, r;
        ll s;
        scanf("%d %d %lld", &l, &r, &s);
        adj[l - 1].push_back({r, s});     // pre[r] - pre[l-1] = s
        adj[r].push_back({l - 1, -s});
    }
    for (int i = 0; i <= N; ++i) comp[i] = -1;
    int cc = 0;
    for (int s = 0; s <= N; ++s) {
        if (comp[s] != -1) continue;
        queue<int> q;
        comp[s] = cc;
        d[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (auto &e : adj[u]) {
                if (comp[e.first] != -1) continue;
                comp[e.first] = cc;
                d[e.first] = d[u] + e.second;
                q.push(e.first);
            }
        }
        ++cc;
    }
    while (Q--) {
        int l, r;
        scanf("%d %d", &l, &r);
        if (comp[l - 1] != comp[r]) puts("UNKNOWN");
        else printf("%lld\n", d[r] - d[l - 1]);
    }
    return 0;
}
