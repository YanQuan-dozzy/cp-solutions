// Lehmer Code
// L_i = 从 A_i 到 A_n 中小于 A_i 的元素个数（等价于 A_i 右边比它小的数的个数）
// 做法：从右往左扫描，用树状数组维护已出现（右侧）元素的名次，
// 对每个 A_i 查询名次比它小的已插入元素个数。O(n log n)。
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

int n;
vector<int> tree;

void update(int i) {
    for (; i <= n; i += i & (-i)) tree[i]++;
}

int query(int i) { // 前缀和 [1..i]
    int s = 0;
    for (; i > 0; i -= i & (-i)) s += tree[i];
    return s;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) scanf("%lld", &a[i]);

    // 离散化（数值可能很大），得到 1..n 的名次
    vector<long long> vals(a);
    sort(vals.begin(), vals.end());
    vector<int> r(n);
    for (int i = 0; i < n; i++)
        r[i] = (int)(lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin()) + 1;

    tree.assign(n + 1, 0);
    vector<int> L(n);
    for (int i = n - 1; i >= 0; i--) {
        L[i] = query(r[i] - 1); // 右侧已插入且名次更小（即数值更小）的个数
        update(r[i]);
    }

    for (int i = 0; i < n; i++)
        printf("%d%c", L[i], i + 1 == n ? '\n' : ' ');
    return 0;
}
