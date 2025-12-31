// 蓝桥杯 2020 省赛 B 组（第二场）F · 成绩分析
//
// 题意：n 个 0..100 的整数分数，输出最高分、最低分、平均分（四舍五入保留两位小数）。
// 关键：平均分不要用浮点 printf("%.2f")，.xx5 边界上会因二进制表示误差舍错方向。
//       直接整数运算做四舍五入：round(sum/n * 100) = (200*sum + n) / (2n)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    int mx = -1, mn = 101;
    long long sum = 0;
    for (int i = 0; i < n; ++i) {
        int x;
        scanf("%d", &x);
        mx = max(mx, x);
        mn = min(mn, x);
        sum += x;
    }
    long long c = (200 * sum + n) / (2LL * n);   // 百分位上的四舍五入结果
    printf("%d\n%d\n%lld.%02lld\n", mx, mn, c / 100, c % 100);
    return 0;
}
