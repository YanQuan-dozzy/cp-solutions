// 蓝桥杯 2024 省赛 C/C++ C 组 · B · 劲舞团
//
// 题意：log.txt 每行「正确字符 敲击字符 毫秒时间戳」。连续 K 次正确敲击且相邻两次间隔
//       均不超过 1000 ms 记为 K 连击，求最长 K。数据文件：samples/log.txt（标准输入读入）。
// 做法：顺序扫描；敲对了就检查上一条是否也敲对且间隔 <= 1000，是则连击数 +1，否则重新计 1；
//       敲错了连击清零。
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
