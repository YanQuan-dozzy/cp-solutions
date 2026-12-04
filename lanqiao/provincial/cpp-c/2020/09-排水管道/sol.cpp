#include <bits/stdc++.h>
using namespace std;

// 排水管道：最终高度严格递减且 h[n] >= 1，即对保留不变的两根 i<j 有
// h[i] >= h[j] + (j - i)，也就是 h[i] + i >= h[j] + j；同时保留的柱子要留出
// 一路降到 1 的空间：h[j] + j >= n + 1
// 于是"不改的柱子"= 满足 h[i]+i >= n+1 的 v[i]=h[i]+i 的最长不升子序列
// 答案 = n - 最长可保留数量
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<long long> tail;   // 长度 len 的不升子序列中最大的结尾值（取负后做不降）
    for (int i = 1; i <= n; ++i) {
        long long h;
        cin >> h;
        long long v = h + i;
        if (v < n + 1) continue;         // 这根不改就降不到 1
        long long key = -v;              // 取负，转成最长不降
        auto it = upper_bound(tail.begin(), tail.end(), key);
        if (it == tail.end()) tail.push_back(key);
        else *it = key;
    }
    cout << n - (long long)tail.size() << '\n';
    return 0;
}
