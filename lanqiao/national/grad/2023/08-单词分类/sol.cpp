// 蓝桥杯 2023 国赛 研究生组 · H · 单词分类
// 题意：从词典选 K 个互不为前缀的单词前缀，覆盖所有单词且每类非空，求方案数 mod 1e9+7。
// 做法：建 Trie。树形背包 DP：f(u,k) 为 u 子树用 k 个前缀覆盖全部单词的方案数。
//       若 u 本身是单词，必须选 u（其自身无法被子节点覆盖），整棵子树归一类；
//       否则合并各子节点的背包，并可选择用 u 覆盖整棵子树（k=1）。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 1000000007;

struct Node {
    int ch[3];
    bool term;
    Node() { ch[0] = ch[1] = ch[2] = -1; term = false; }
};
vector<Node> tr(1);

int idx(char c) { return c == 'l' ? 0 : c == 'q' ? 1 : 2; }

void insert(const string& s) {
    int u = 0;
    for (char c : s) {
        int t = idx(c);
        if (tr[u].ch[t] < 0) { tr[u].ch[t] = (int)tr.size(); tr.push_back(Node()); }
        u = tr[u].ch[t];
    }
    tr[u].term = true;
}

vector<ll> dfs(int u, int K) {
    vector<ll> f(K + 1, 0);
    if (tr[u].term) { f[1] = 1; return f; }  // 单词结点必须被选为前缀

    vector<vector<ll>> child;
    for (int t = 0; t < 3; ++t)
        if (tr[u].ch[t] >= 0) child.push_back(dfs(tr[u].ch[t], K));

    if (child.empty()) { f[1] = 1; return f; }

    vector<ll> g(K + 1, 0);
    g[0] = 1;
    for (const auto& c : child) {
        vector<ll> ng(K + 1, 0);
        for (int a = 0; a <= K; ++a)
            for (int b = 0; b <= K - a; ++b)
                ng[a + b] = (ng[a + b] + g[a] * c[b]) % MOD;
        g = ng;
    }
    f = g;
    f[1] = (f[1] + 1) % MOD;  // 选 u 覆盖整棵子树
    return f;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    cin >> N >> K;
    for (int i = 0; i < N; ++i) { string s; cin >> s; insert(s); }

    vector<ll> f = dfs(0, K);
    cout << f[K] << "\n";
    return 0;
}
