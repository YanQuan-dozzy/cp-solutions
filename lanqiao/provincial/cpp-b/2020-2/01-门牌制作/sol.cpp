// 蓝桥杯 2020 省赛 B 组（第二场）A · 门牌制作
//
// 题意：门牌号 1..2020，统计所有门牌上数字字符 '2' 一共用了多少个。
// 做法：逐个数位枚举，O(n log n)，n = 2020，瞬间出结果。
// 答案：624
#include <bits/stdc++.h>
using namespace std;

int main() {
    int cnt = 0;
    for (int i = 1; i <= 2020; ++i)
        for (int x = i; x > 0; x /= 10)
            if (x % 10 == 2) ++cnt;
    cout << cnt << '\n';
    return 0;
}
