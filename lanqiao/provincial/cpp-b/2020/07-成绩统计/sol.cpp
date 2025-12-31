// 蓝桥杯 2020 省赛 B 组 G · 成绩统计
//
// 题意：给定 n 个 0..100 的分数，输出及格率（>=60）与优秀率（>=85），百分号前四舍五入取整。
// 做法：一次遍历分别累计及格人数与优秀人数，再算 100.0 * cnt / n 四舍五入。
// 复杂度：O(n) 时间，O(1) 额外空间。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    int pass = 0, excellent = 0;
    for (int i = 0; i < n; ++i) {
        int s;
        scanf("%d", &s);
        if (s >= 60) ++pass;
        if (s >= 85) ++excellent;
    }
    // 四舍五入：+0.5 后截断；两个比例都在 [0,100]，不会溢出
    int p = (int)(100.0 * pass / n + 0.5);
    int e = (int)(100.0 * excellent / n + 0.5);
    printf("%d%%\n%d%%\n", p, e);
    return 0;
}
