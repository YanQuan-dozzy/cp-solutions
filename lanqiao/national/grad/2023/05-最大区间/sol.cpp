// 蓝桥杯 2023 国赛 研究生组 · E · 最大区间
// 题意：求区间 (R-L+1) * min(A_L..A_R) 的最大值（柱状图最大矩形）。
// 做法：单调栈求每个元素作为最小值时向左/向右能延伸的最远位置，再取最大值。
// 复杂度：O(n)，答案可能达到 3e5 * 1e9，使用 long long。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> a(n);
    for (auto &x : a) cin >> x;

    vector<int> st;
    st.reserve(n);
    vector<int> L(n), R(n);

    // 向左：第一个严格小于 a[i] 的位置
    for (int i = 0; i < n; ++i) {
        while (!st.empty() && a[st.back()] >= a[i]) st.pop_back();
        L[i] = st.empty() ? 0 : st.back() + 1;
        st.push_back(i);
    }
    st.clear();
    // 向右：第一个严格小于 a[i] 的位置
    for (int i = n - 1; i >= 0; --i) {
        while (!st.empty() && a[st.back()] >= a[i]) st.pop_back();
        R[i] = st.empty() ? n - 1 : st.back() - 1;
        st.push_back(i);
    }

    long long ans = 0;
    for (int i = 0; i < n; ++i) {
        ans = max(ans, a[i] * (R[i] - L[i] + 1));
    }
    cout << ans << "\n";
    return 0;
}
