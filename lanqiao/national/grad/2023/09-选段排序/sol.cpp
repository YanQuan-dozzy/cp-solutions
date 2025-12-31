// 蓝桥杯 2023 国赛 研究生组 · I · 选段排序
// 题意：可任选一个区间升序排序一次，求排序后 A_q - A_p 的最大值（p<q）。
// 做法：枚举最优区间必以 p 为左端点（Type I）或以 q 为右端点（Type II）；
//       用 Fenwick 维护区间内元素的多重集，支持求第 k 小。
// 复杂度：O(n log n)，坐标离散化；答案用 long long。
#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
    int n;
    vector<int> t;
    Fenwick(int n) : n(n), t(n + 1, 0) {}
    void add(int i, int v) { for (; i <= n; i += i & -i) t[i] += v; }
    // 第 k 小（1-based）对应的离散化下标
    int kth(int k) {
        int idx = 0;
        int bit = 1;
        while (bit * 2 <= n) bit *= 2;
        for (; bit; bit >>= 1) {
            if (idx + bit <= n && t[idx + bit] < k) {
                idx += bit;
                k -= t[idx];
            }
        }
        return idx + 1;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, p, q;
    cin >> n >> p >> q;
    vector<int> A(n);
    for (auto &x : A) cin >> x;

    vector<int> val = A;
    sort(val.begin(), val.end());
    val.erase(unique(val.begin(), val.end()), val.end());
    int m = val.size();
    auto id = [&](int x) {
        return int(lower_bound(val.begin(), val.end(), x) - val.begin()) + 1;
    };

    long long ans = LLONG_MIN;

    // Type I：区间左端点固定为 p，右端点 R 从 p 向右扩展
    {
        Fenwick fen(m);
        int mn = INT_MAX;
        // R < q：q 不受影响，A_p 变为区间最小值
        for (int R = p; R <= q - 1; ++R) mn = min(mn, A[R - 1]);
        if (q - 1 >= p) ans = max(ans, (long long)A[q - 1] - mn);
        else ans = max(ans, (long long)A[q - 1] - A[p - 1]);

        // R >= q：两端都在区间内，A_p 为最小值，A_q 为第 (q-p+1) 小
        int k = q - p + 1;
        mn = INT_MAX;
        for (int R = p; R <= n; ++R) {
            fen.add(id(A[R - 1]), 1);
            mn = min(mn, A[R - 1]);
            if (R >= q) {
                int kth = val[fen.kth(k) - 1];
                ans = max(ans, (long long)kth - mn);
            }
        }
    }

    // Type II：区间右端点固定为 q，左端点 L 从 q 向左扩展
    {
        Fenwick fen(m);
        int mx = INT_MIN;
        // L > p：p 不受影响，A_q 变为区间最大值
        for (int L = p + 1; L <= q; ++L) mx = max(mx, A[L - 1]);
        if (p + 1 <= q) ans = max(ans, mx - (long long)A[p - 1]);
        else ans = max(ans, (long long)A[q - 1] - A[p - 1]);

        for (int L = q; L >= 1; --L) {
            fen.add(id(A[L - 1]), 1);
            mx = max(mx, A[L - 1]);
            if (L <= p) {
                int rk = p - L + 1;  // A_p 为第 rk 小
                int kth = val[fen.kth(rk) - 1];
                ans = max(ans, (long long)mx - kth);
            }
        }
    }

    cout << ans << "\n";
    return 0;
}
