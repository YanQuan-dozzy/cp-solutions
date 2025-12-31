// 蓝桥杯 2020 省赛 第三场 C/C++ B 组 · C · 车牌
// 组别：C/C++ A 组 · C/C++ B 组（洛谷 P8721 填空问题 C）
//
// 题意：车牌 6 位，前 3 位取自数字 0-9 或字母 A-F 共 16 种，后 3 位只能取数字 0-9；
//       要求车牌中不存在连续 3 位相同的字符（任何位置都不允许）。求合法车牌数。
// 做法：直接枚举 16^3 * 10^3 = 4 096 000 种，用 6 个字符编码后检查 4 个长度 3 的窗口。
// 复杂度：O(16^3 * 10^3)。答案 4002750。
#include <bits/stdc++.h>
using namespace std;

// 统一编码：0-9 表示数字，10-15 表示 A-F
static bool ok(int c[6]) {
    for (int i = 0; i + 2 < 6; ++i)
        if (c[i] == c[i + 1] && c[i + 1] == c[i + 2]) return false;
    return true;
}

int main() {
    long long cnt = 0;
    int c[6];
    for (c[0] = 0; c[0] < 16; ++c[0])
        for (c[1] = 0; c[1] < 16; ++c[1])
            for (c[2] = 0; c[2] < 16; ++c[2])
                for (c[3] = 0; c[3] < 10; ++c[3])
                    for (c[4] = 0; c[4] < 10; ++c[4])
                        for (c[5] = 0; c[5] < 10; ++c[5])
                            if (ok(c)) ++cnt;
    printf("%lld\n", cnt);
    return 0;
}
