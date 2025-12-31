#include <bits/stdc++.h>
using namespace std;

struct BIT {                       // 前缀最大值树状数组
    int n;
    vector<int> t;
    explicit BIT(int n) : n(n), t(n + 1, 0) {}
    void update(int i, int v) { for (; i <= n; i += i & -i) t[i] = max(t[i], v); }
    int query(int i) { int r = 0; for (; i > 0; i -= i & -i) r = max(r, t[i]); return r; }
};

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> a(n);
    for (auto& x : a) scanf("%d", &x);

    // 离散化（严格比较，只用到大小关系）
    vector<int> v = a;
    sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());
    int m = (int)v.size();
    auto rank_of = [&](int x) { return int(lower_bound(v.begin(), v.end(), x) - v.begin()) + 1; };

    // up[i] = 1 + max{ up[j] : j < i, a[j] < a[i] }
    vector<int> up(n, 1);
    BIT f(m);
    for (int i = 0; i < n; ++i) {
        int r = rank_of(a[i]);
        up[i] = f.query(r - 1) + 1;
        f.update(r, up[i]);
    }

    // down[i] = 1 + max{ down[j] : j > i, a[j] < a[i] }：从右往左扫，
    // 树状数组里已存的都是 j > i 的位置，直接取「值更小」的前缀最大值
    vector<int> down(n, 1);
    BIT g(m);
    for (int i = n - 1; i >= 0; --i) {
        int r = rank_of(a[i]);
        down[i] = g.query(r - 1) + 1;
        g.update(r, down[i]);
    }

    int bestLen = 0, bestDiff = INT_MAX, bestIdx = -1;
    for (int i = 0; i < n; ++i) {
        if (up[i] < 2 || down[i] < 2) continue;         // 峰必须在中间
        int len = up[i] + down[i] - 1;
        int diff = abs(up[i] - down[i]);
        if (len > bestLen || (len == bestLen && diff < bestDiff)) {
            bestLen = len; bestDiff = diff; bestIdx = i;
        }
    }

    if (bestIdx < 0) { printf("No peak shape\n"); return 0; }
    printf("%d %d %d\n", bestLen, bestIdx + 1, a[bestIdx]);
    return 0;
}
