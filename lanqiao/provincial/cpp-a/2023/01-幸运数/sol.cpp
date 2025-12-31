// 蓝桥杯 2023 省赛 C/C++ A 组 · A · 幸运数
// 题意：统计 [1,1e8] 中「数位个数为偶数且前半数位之和 == 后半数位之和」的整数个数。
// 做法：2k 位数唯一拆成「k 位首位非零的前缀」+「k 位后缀」，两部分数位和相等即可；
//       用数位和 DP 求出两部分各自的和分布，按和做点积累加，k=1..4。
// 复杂度：O(k·9k·10)，实测即时出解。答案：4430091。
#include <bits/stdc++.h>
using namespace std;

int main() {
    const int K = 4, S = 9 * K;  // 最多 4+4 位，半段数位和最大 36
    static long long tail[K + 1][S + 1];  // tail[k][s]：k 位数字串（允许前导零）数位和为 s 的个数
    static long long head[K + 1][S + 1];  // head[k][s]：k 位正整数（首位非零）数位和为 s 的个数
    tail[0][0] = 1;
    for (int k = 1; k <= K; ++k)
        for (int s = 0; s <= S; ++s)
            for (int d = 0; d <= 9 && d <= s; ++d) tail[k][s] += tail[k - 1][s - d];
    for (int k = 1; k <= K; ++k)  // 首位取 1~9，其余 k-1 位任意
        for (int s = 0; s <= S; ++s)
            for (int d = 1; d <= 9 && d <= s; ++d) head[k][s] += tail[k - 1][s - d];

    long long ans = 0;
    for (int k = 1; k <= K; ++k)
        for (int s = 0; s <= S; ++s) ans += head[k][s] * tail[k][s];
    cout << ans << '\n';
    return 0;
}
