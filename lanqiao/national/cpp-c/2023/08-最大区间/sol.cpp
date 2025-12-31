// 蓝桥杯 2023 国赛 C/C++ C 组 · H · 最大区间
// 洛谷 P12241  https://www.luogu.com.cn/problem/P12241
// 题意：求 (R-L+1)·min(A_L..A_R) 的最大值（柱状图最大矩形变体）。
// 做法：单调栈求每个元素作为最小值的左右最远边界，ans = max(a[i]·(R[i]-L[i]-1))。
// 复杂度 O(n)，n ≤ 3e5，A_i ≤ 1e9，答案用 long long。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> a(n);
    for (auto &x : a) cin >> x;

    vector<int> L(n), R(n);
    stack<int> st;

    for (int i = 0; i < n; ++i) {
        while (!st.empty() && a[st.top()] >= a[i]) st.pop();
        L[i] = st.empty() ? -1 : st.top();
        st.push(i);
    }
    while (!st.empty()) st.pop();
    for (int i = n - 1; i >= 0; --i) {
        while (!st.empty() && a[st.top()] > a[i]) st.pop();
        R[i] = st.empty() ? n : st.top();
        st.push(i);
    }

    long long ans = 0;
    for (int i = 0; i < n; ++i) {
        ans = max(ans, a[i] * (R[i] - L[i] - 1));
    }
    cout << ans << "\n";
    return 0;
}
