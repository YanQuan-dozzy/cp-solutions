// 蓝桥杯 2024 省赛 研究生组 · C · 封闭图形个数
//
// 题意：按蓝桥王国规则排序：封闭图形个数少的小，个数相同则数值小的在前。
//       0/4/6/9 各 1 个，8 有 2 个，其余 0 个（与 2024 省赛 C 组 D 题同题）。
// 做法：逐位累加得到每个数的封闭图形数，按 (个数, 数值) 双关键字升序排序。
// 复杂度：O(n log n)
#include <bits/stdc++.h>
using namespace std;

static int holes(int x) {
    static const int h[10] = {1, 0, 0, 0, 1, 0, 1, 0, 2, 1};
    if (x == 0) return h[0];
    int s = 0;
    while (x) { s += h[x % 10]; x /= 10; }
    return s;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<pair<int, int>> v(n);
    for (int i = 0; i < n; ++i) {
        int x;
        scanf("%d", &x);
        v[i] = {holes(x), x};
    }
    sort(v.begin(), v.end());
    for (int i = 0; i < n; ++i) printf("%d%c", v[i].second, i + 1 == n ? '\n' : ' ');
    return 0;
}
