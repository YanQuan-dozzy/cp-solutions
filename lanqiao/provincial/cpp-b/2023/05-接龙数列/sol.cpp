// 蓝桥杯 2023 省赛 C/C++ B 组 E · 接龙数列
//
// 题意：删去最少的数，使剩下的数列是「接龙数列」（后一个数的首位 = 前一个数的末位）。
// 做法：等价于求最长的接龙子序列。只需记住每条链「最后一个数的末位数字」：
//   dp[t] = 以末位数字为 t 的数结尾的最长接龙子序列长度；处理数 a（首位 h、末位 t）时 dp[t] = max(dp[t], dp[h] + 1)。
//   复杂度 O(N)，答案 N - max(dp)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    int dp[10] = {0};
    char buf[16];
    for (int i = 0; i < n; ++i) {
        scanf("%s", buf);
        int h = buf[0] - '0';
        int t = buf[strlen(buf) - 1] - '0';
        dp[t] = max(dp[t], dp[h] + 1);
    }
    printf("%d\n", n - *max_element(dp, dp + 10));
    return 0;
}
