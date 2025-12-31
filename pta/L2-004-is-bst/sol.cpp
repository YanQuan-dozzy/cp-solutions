#include <bits/stdc++.h>
using namespace std;

int N;
vector<int> pre, post;

// mir=false: 普通 BST（左 < 根，右 >= 根）
// mir=true : 镜像（左 >= 根，右 < 根）
bool build(int l, int r, bool mir) {
    if (l > r) return true;
    int root = pre[l];
    int i = l + 1;
    if (!mir) {
        while (i <= r && pre[i] < root) ++i;
        int j = i;
        while (j <= r && pre[j] >= root) ++j;
        if (j <= r) return false;
        if (!build(l + 1, i - 1, mir)) return false;
        if (!build(i, r, mir)) return false;
    } else {
        while (i <= r && pre[i] >= root) ++i;
        int j = i;
        while (j <= r && pre[j] < root) ++j;
        if (j <= r) return false;
        if (!build(l + 1, i - 1, mir)) return false;
        if (!build(i, r, mir)) return false;
    }
    post.push_back(root);
    return true;
}

int main() {
    if (!(cin >> N)) return 0;
    pre.resize(N);
    for (int i = 0; i < N; ++i) cin >> pre[i];
    bool ok = build(0, N - 1, false);
    if (!ok) { post.clear(); ok = build(0, N - 1, true); }
    if (!ok) { cout << "NO\n"; return 0; }
    cout << "YES\n";
    for (int i = 0; i < (int)post.size(); ++i) {
        if (i) cout << ' ';
        cout << post[i];
    }
    cout << '\n';
    return 0;
}
