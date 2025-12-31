// 翻倍（21257）
// 从左往右处理，要求序列最终单调不降：每读到一个数取 log2 后，
// 若比前一个数小，就把前一个数的「翻倍次数」按最小代价抬高到不小于它。
// log2 单调，用 double 存指数即可；代价累加后输出。
// 复杂度：O(n)
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    const double EPS = 1e-8;
    long long cost = 0;
    double bar = -1.0;                    // 前一个数抬高后的 log2 值

    for (int i = 0; i < n; ++i) {
        long long x;
        cin >> x;
        double cur = log2((double)x);
        if (cur < bar - EPS) {            // 需要翻倍才能不低于前一个
            int k = (int)ceil(bar - cur - EPS);
            cost += k;
            cur += k;
        }
        bar = cur;
    }

    cout << cost << '\n';
    return 0;
}
