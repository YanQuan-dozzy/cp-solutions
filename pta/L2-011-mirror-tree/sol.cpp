#include <bits/stdc++.h>
using namespace std;

int n;
vector<int> ino, pre;
unordered_map<int,int> posIn;
vector<int> lc, rc;

int build(int preL, int preR, int inL, int inR) {
    if (preL > preR) return -1;
    int root = pre[preL];
    int mid = posIn[root];
    int leftSize = mid - inL;
    lc[root] = build(preL + 1, preL + leftSize, inL, mid - 1);
    rc[root] = build(preL + leftSize + 1, preR, mid + 1, inR);
    return root;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    ino.resize(n);
    pre.resize(n);
    for (int i = 0; i < n; ++i) { scanf("%d", &ino[i]); }
    for (int i = 0; i < n; ++i) { scanf("%d", &pre[i]); }
    for (int i = 0; i < n; ++i) posIn[ino[i]] = i;

    int maxV = 0;
    for (int i = 0; i < n; ++i) maxV = max(maxV, ino[i]);
    lc.assign(maxV + 1, -1);
    rc.assign(maxV + 1, -1);

    int root = build(0, n - 1, 0, n - 1);
    vector<int> order;
    queue<int> q;
    q.push(root);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        order.push_back(u);
        if (rc[u] != -1) q.push(rc[u]); // 镜面：先右后左
        if (lc[u] != -1) q.push(lc[u]);
    }
    for (int i = 0; i < (int)order.size(); ++i) {
        if (i) printf(" ");
        printf("%d", order[i]);
    }
    printf("\n");
    return 0;
}
