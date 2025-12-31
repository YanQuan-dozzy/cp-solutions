// 蓝桥杯 2020 省赛 C/C++ A 组 · A · 门牌制作
//
// 题意：把 1..2020 每个门牌号按十进制写出来，统计一共用到多少个数字字符 '2'。
// 做法：枚举 1..2020，逐位剥离数字（x % 10、x /= 10）累加 2 的个数。
// 复杂度 O(2020 × 4)。答案：624。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int cnt = 0;
    for (int i = 1; i <= 2020; ++i)
        for (int x = i; x; x /= 10)
            if (x % 10 == 2) ++cnt;
    printf("%d\n", cnt);
    return 0;
}
