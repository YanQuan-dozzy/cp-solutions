// 蓝桥杯 2021 省赛 B 组 F · 时间显示
//
// 题意：给定从 1970-01-01 00:00:00 起经过的毫秒数，输出对应的时分秒（舍去毫秒、不显示日期）。
// 做法：毫秒先整除 1000 得到秒（舍去），再对一天的 86400 秒取模，最后拆成时/分/秒。
//   输入可达 1e18，必须用 long long（1e18 毫秒约 3170 万年）。
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long ms;
    if (scanf("%lld", &ms) != 1) return 0;
    long long sec = ms / 1000;        // 毫秒直接舍去
    sec %= 86400;                     // 只关心一天内的时刻
    printf("%02lld:%02lld:%02lld\n", sec / 3600, sec / 60 % 60, sec % 60);
    return 0;
}
