// 蓝桥杯 2021 省赛 B 组 A · 空间
//
// 题意：256 MB 内存能存多少个 32 位（4 字节）整数。
// 做法：单位换算。256 MB = 256 * 1024 * 1024 字节，除以 4。
// 答案：67108864
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long bytes = 256LL * 1024 * 1024;   // 1 MB = 1024 KB = 1024*1024 B
    printf("%lld\n", bytes / 4);             // 每个 int 占 4 字节
    return 0;
}
