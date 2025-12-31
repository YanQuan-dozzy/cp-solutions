// 蓝桥杯 2024 省赛 C/C++ C 组 · D · 封闭图形个数
//
// 题意：按「封闭图形个数」为第一关键字、数值为第二关键字升序排序。
//       0/4/6/9 各 1 个封闭图形，8 有 2 个，其余数字 0 个。
// 做法：预处理每个数的封闭图形数（逐位累加），按 (个数, 数值) 排序输出。
// 复杂度：O(n log n)
#include <bits/stdc++.h>
using namespace std;

static int holes(int x) {
    static const int h[10] = {1, 0, 0, 0, 1, 0, 1, 0, 2, 1};
    int s = 0;
    if (x == 0) return h[0];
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
