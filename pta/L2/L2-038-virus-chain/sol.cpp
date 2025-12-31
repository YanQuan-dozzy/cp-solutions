#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<vector<int>> ch(n);
    vector<int> indeg(n, 0);
    for (int i = 0; i < n; ++i) {
        int k;
        scanf("%d", &k);
        ch[i].resize(k);
        for (int j = 0; j < k; ++j) {
            scanf("%d", &ch[i][j]);
            ++indeg[ch[i][j]];
        }
    }
    int root = 0;
    for (int i = 0; i < n; ++i) if (indeg[i] == 0) { root = i; break; }

    vector<int> order;
    order.reserve(n);
    vector<int> st;
    st.push_back(root);
    while (!st.empty()) {
        int u = st.back(); st.pop_back();
        order.push_back(u);
        for (int v : ch[u]) st.push_back(v);
    }

    vector<int> h(n, 1), nxt(n, -1);
    for (int idx = (int)order.size() - 1; idx >= 0; --idx) {
        int u = order[idx];
        int bestH = 0, bestV = -1;
        for (int v : ch[u]) {
            if (h[v] > bestH || (h[v] == bestH && v < bestV)) { bestH = h[v]; bestV = v; }
        }
        h[u] = bestH + 1;
        nxt[u] = bestV;
    }

    printf("%d\n", h[root]);
    vector<int> path;
    for (int u = root; u != -1; u = nxt[u]) path.push_back(u);
    for (size_t i = 0; i < path.size(); ++i) {
        if (i) printf(" ");
        printf("%d", path[i]);
    }
    printf("\n");
    return 0;
}
