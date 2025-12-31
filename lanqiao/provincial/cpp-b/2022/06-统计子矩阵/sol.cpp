// 蓝桥杯 2022 省赛 C/C++ B 组 · F · 统计子矩阵
//
// 题意：N x M 矩阵（元素非负），统计和不超过 K 的子矩阵个数。
// 做法：枚举上边界 top 与下边界 bottom，把两行之间的列和压成一维数组 col[]，
//   再用双指针（元素非负所以单调）统计「和 <= K 的子数组个数」，累加即答案。
// 复杂度：O(N^2 * M) = 500^2*500 = 1.25e8，实测可过。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static int a[505][505];
static ll col[505];

int main() {
    int n, m;
    ll K;
    if (scanf("%d %d %lld", &n, &m, &K) != 3) return 0;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) scanf("%d", &a[i][j]);

    ll ans = 0;
    for (int top = 0; top < n; ++top) {
        for (int j = 0; j < m; ++j) col[j] = 0;
        for (int bot = top; bot < n; ++bot) {
            for (int j = 0; j < m; ++j) col[j] += a[bot][j];
            // 双指针统计右端为 r 的合法左端个数
            ll sum = 0;
            int l = 0;
            for (int r = 0; r < m; ++r) {
                sum += col[r];
                while (sum > K) sum -= col[l++];
                ans += r - l + 1;
            }
        }
    }
    printf("%lld\n", ans);
    return 0;
}
