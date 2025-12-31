#include <bits/stdc++.h>
using namespace std;

int n;
vector<int> post;
vector<int> lc, rc;
vector<int> B, R;          // 位掩码：黑高集合（第 h 位为 1）
bool ok = true;

// 由后序还原 BST：最后一个元素是根，前面按值切分成左右两段
int build(int l, int r) {
    if (l > r) return -1;
    int root = post[r];
    int i = l;
    while (i < r && post[i] < root) ++i;
    for (int k = i; k < r; ++k)
        if (post[k] < root) { ok = false; }     // 右子树里不该有更小的值
    int id = (int)lc.size();
    lc.push_back(-1); rc.push_back(-1);
    int L = build(l, i - 1);
    int Rr = build(i, r - 1);
    lc[id] = L; rc[id] = Rr;
    return id;
}

// 黑高定义：从该结点到 NULL 叶子的路径上黑结点个数（含 NULL，含自己若为黑）
void dfs(int u) {
    if (u < 0) return;
    int l = lc[u], r = rc[u];
    dfs(l); dfs(r);

    int anyL, anyR, blackL, blackR;
    if (l < 0) { anyL = 1 << 1; blackL = 1 << 1; }      // NULL 视为黑，黑高 1
    else { anyL = B[l] | R[l]; blackL = B[l]; }
    if (r < 0) { anyR = 1 << 1; blackR = 1 << 1; }
    else { anyR = B[r] | R[r]; blackR = B[r]; }

    // u 为黑：两个孩子黑高相同，h = 孩子黑高 + 1
    int common = anyL & anyR;
    B[u] = common << 1;
    // u 为红：两个孩子必须都是黑，且黑高相同，h = 孩子黑高
    R[u] = blackL & blackR;
}

int main() {
    int K;
    if (scanf("%d", &K) != 1) return 0;
    while (K--) {
        scanf("%d", &n);
        post.assign(n, 0);
        for (int i = 0; i < n; ++i) scanf("%d", &post[i]);
        lc.clear(); rc.clear();
        ok = true;
        int root = build(0, n - 1);
        if (!ok) { printf("No\n"); continue; }
        B.assign(lc.size(), 0);
        R.assign(lc.size(), 0);
        dfs(root);
        // 根必须能染成黑色
        printf(B[root] ? "Yes\n" : "No\n");
    }
    return 0;
}
