// 蓝桥杯 2024 省赛 研究生组 · A · 劲舞团
//
// 题意：数据文件 log.txt，每行「正确字符 敲击字符 毫秒时间戳」。连续 K 次正确敲击且相邻两次
//       间隔均不超过 1000 ms 记为 K 连击，求最长 K。（与 2024 省赛 C 组 B 题同题）
// 做法：顺序扫描；敲对时若上一次也敲对且间隔 <= 1000 则连击 +1，否则重新计 1；敲错清零。
// 复杂度：O(n)
#include <bits/stdc++.h>
using namespace std;

int main() {
    char a[8], b[8];
    long long t;
    long long best = 0, cur = 0, prev = -1;
    while (scanf("%s %s %lld", a, b, &t) == 3) {
        if (a[0] == b[0]) {
            if (prev >= 0 && t - prev <= 1000) ++cur;
            else cur = 1;
            best = max(best, cur);
            prev = t;
        } else {
            cur = 0;
            prev = -1;
        }
    }
    printf("%lld\n", best);   // 9
    return 0;
}
