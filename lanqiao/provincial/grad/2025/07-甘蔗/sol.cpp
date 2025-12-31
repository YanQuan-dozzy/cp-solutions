// 蓝桥杯 2025 省赛 研究生组 · G · 甘蔗
//
// 题意：n 根甘蔗高 a_i，可把某根砍到任意 x < a_i。砍完后要求相邻高度差 |a_i - a_{i+1}| ∈ B，
//       求最少砍几根（无解输出 -1）。
// 做法：DP，dp[h] = 前一根高度为 h 时「未砍」的最多个数。转移
//         ndp[h2] = max_{h} dp[h] + [h2 == a_i]，其中 h2 <= a_i 且 |h2 - h| ∈ B。
//       答案 = n - max dp。
// 复杂度：O(n * maxA * |B|)
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<int> a(n);
    int maxA = 0;
    for (auto& x : a) { scanf("%d", &x); maxA = max(maxA, x); }
    vector<int> b(m);
    for (auto& x : b) scanf("%d", &x);
    sort(b.begin(), b.end());
    b.erase(unique(b.begin(), b.end()), b.end());

    const int NEG = -1000000;
    vector<int> dp(maxA + 1, NEG), ndp(maxA + 1, NEG);
    for (int h = 0; h <= a[0]; ++h) dp[h] = (h == a[0]) ? 1 : 0;   // 第一根可砍到任意更小值

    for (int i = 1; i < n; ++i) {
        fill(ndp.begin(), ndp.end(), NEG);
        for (int h = 0; h <= maxA; ++h) {
            if (dp[h] == NEG) continue;
            for (int d : b) {
                int h1 = h - d, h2 = h + d;
                if (h1 >= 0 && h1 <= a[i])
                    ndp[h1] = max(ndp[h1], dp[h] + (h1 == a[i]));
                if (d != 0 && h2 >= 0 && h2 <= a[i])
                    ndp[h2] = max(ndp[h2], dp[h] + (h2 == a[i]));
            }
        }
        dp.swap(ndp);
    }
    int best = NEG;
    for (int h = 0; h <= a[n - 1]; ++h) best = max(best, dp[h]);
    printf("%d\n", best <= NEG ? -1 : n - best);
    return 0;
}
