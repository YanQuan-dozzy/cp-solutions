// 蓝桥杯 2024 省赛 C/C++ B 组 · A · 握手问题
//
// 题意：50 人两两之间都要握手一次，但其中 7 人彼此之间不握手（这 7 人与其余 43 人照常握手）。
// 做法：把握手看成完全图的边。50 人共有 C(50,2) 条边，7 人之间缺失 C(7,2) 条边，相减即可。
// 复杂度：O(1)。
// 答案：1204
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long all = 50LL * 49 / 2;   // 1225
    long long miss = 7LL * 6 / 2;    // 21
    printf("%lld\n", all - miss);
    return 0;
}
