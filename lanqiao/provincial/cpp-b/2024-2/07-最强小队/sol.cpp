// 蓝桥杯 2024 省赛 第二场 C/C++ B 组 · G · 最强小队
//
// 题意：从序列中选一个子序列（保持次序），要求首尾两个元素都严格大于中间所有元素，求最长长度。
// 做法：枚举"首尾里较小那个"是谁。设选中的首尾位置为 i<j。
//   · 若 a_i <= a_j：中间元素必须都 < a_i <= a_j。令 R(i) 是 i 之后第一个 a >= a_i 的位置，
//     则所有可行的 j 只能是 R(i)（i..R(i)-1 之间的元素都 < a_i，取更近的 j 只会更短），
//     候选长度 R(i) - i + 1。用单调栈一次求出所有 R(i)。
//   · 若 a_j <= a_i：把数组翻转后就是上一类，再做一遍即可。
//   答案取所有候选（含长度 1）的最大值。
// 复杂度：O(n)。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// 统计"a[i] <= a[j] 且中间全部严格小于 a[i]"这一类的最大长度
int solveOneDirection(const vector<ll>& a) {
    int n = (int)a.size();
    vector<int> R(n, -1);
    vector<int> st;
    st.reserve(n);
    for (int i = n - 1; i >= 0; --i) {
        while (!st.empty() && a[st.back()] < a[i]) st.pop_back();
        R[i] = st.empty() ? -1 : st.back();       // 右侧第一个 >= a[i] 的位置
        st.push_back(i);
    }
    int best = n > 0 ? 1 : 0;
    for (int i = 0; i < n; ++i)
        if (R[i] != -1) best = max(best, R[i] - i + 1);
    return best;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<ll> a(n);
    for (int i = 0; i < n; ++i) scanf("%lld", &a[i]);
    vector<ll> ra(a.rbegin(), a.rend());
    printf("%d\n", max(solveOneDirection(a), solveOneDirection(ra)));
    return 0;
}
