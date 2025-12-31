// 蓝桥杯 2025 省赛 第二场 C/C++ B 组 · E · 数列差分
//
// 题意：可任意改动 B 中的若干个数、并任意重排 B，问最少改几个数才能使所有 a_i - b_i > 0。
// 做法：改数等价于「删掉不匹配的元素再补新数」，所以要保留尽量多的 B 中元素能配上。
//       条件 b < a 有单调性：把 A、B 都升序，双指针贪心为每个 a 配当前最小的可用 b，
//       配上的对数即最大匹配数 m，答案 = n - m。
// 复杂度：O(n log n)（排序）。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<ll> a(n), b(n);
    for (int i = 0; i < n; ++i) scanf("%lld", &a[i]);
    for (int i = 0; i < n; ++i) scanf("%lld", &b[i]);
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    int matched = 0;                      // 已配上的 (a, b) 对数
    int j = 0;                            // b 中下一个未使用的下标
    for (int i = 0; i < n && j < n; ++i) {
        if (b[j] < a[i]) {                // b[j] 是剩余 b 里最小的，它能配上就立刻配上
            ++matched;
            ++j;
        }
        // 否则 b[j] >= a[i]，这个 a 谁也配不上（比它大的 b 更不可能），跳过它
    }
    printf("%d\n", n - matched);
    return 0;
}
