// 蓝桥杯 2021 省赛 B 组 B · 卡片
//
// 题意：0~9 的卡片各 2021 张，从 1 开始连续拼正整数，每拼一个数就把用到的数字卡片消耗掉，
//   问最多能连续拼到多少。
//
// 做法：逐个枚举 i，统计 i 的十进制各数字用量，若某种卡片不够就停止，答案是 i-1。
//   直接模拟即可，答案只有几千，O(答案 * 位数)。
// 答案：3181
#include <bits/stdc++.h>
using namespace std;

int main() {
    int cnt[10];
    for (int i = 0; i < 10; ++i) cnt[i] = 2021;

    for (int x = 1;; ++x) {
        int need[10] = {0};
        for (int t = x; t > 0; t /= 10) ++need[t % 10];

        bool ok = true;
        for (int d = 0; d < 10; ++d)
            if (need[d] > cnt[d]) { ok = false; break; }

        if (!ok) { printf("%d\n", x - 1); return 0; }   // x 拼不出来，最多到 x-1

        for (int d = 0; d < 10; ++d) cnt[d] -= need[d];
    }
}
