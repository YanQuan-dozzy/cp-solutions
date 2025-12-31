// 数字配对（21211）
// 每次可以从序列里挑两个值相差 1 的数配对（下标小的在前），已配对的下标不能再用，求最多配对数。
// 做法：按值分桶存下标，从最小值往最大值扫，相邻两个桶之间用「从末尾往前」的双指针贪心配对；
//       配掉的元素打上已用标记，轮到它当左边的桶时自然跳过（保证不会重复配对）。
// 复杂度：O(n + V)，V 为值域
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> value(n);
    vector<vector<int>> bucket(1000002);   // 值 → 出现的下标
    vector<char> used(n, 0);
    int low = INT_MAX, high = 0;

    for (int i = 0; i < n; ++i) {
        cin >> value[i];
        bucket[value[i]].push_back(i);
        low = min(low, value[i]);
        high = max(high, value[i]);
    }

    long long pairs = 0;
    for (int v = low; v < high;) {
        if (bucket[v].empty()) { ++v; continue; }
        if (bucket[v + 1].empty()) { v += 2; continue; }

        int left = (int)bucket[v].size() - 1;        // 左桶从后往前
        int right = (int)bucket[v + 1].size() - 1;   // 右桶从后往前

        while (left >= 0 && right >= 0) {
            int li = bucket[v][left];
            int ri = bucket[v + 1][right];
            if (used[li]) { --left; continue; }       // 上一轮已配掉
            if (used[ri]) { --right; continue; }
            if (li < ri) {                            // 下标在前，可以配
                ++pairs;
                used[ri] = 1;
                --right;
            }
            --left;
        }
        ++v;
    }

    cout << pairs << '\n';
    return 0;
}
