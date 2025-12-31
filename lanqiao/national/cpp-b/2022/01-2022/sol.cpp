// 蓝桥杯 2022 国赛 C/C++ B 组 · A · 2022
// 题意：把 2022 拆成 10 个互不相同的正整数之和，顺序不同算同一种，求方案数。
// 做法：等价于从 1..2022 中选恰好 10 个不同的数、和为 2022 的子集数（0/1 背包 DP）。
// 独立互证：另用“不同部分分拆”递推 D(k,s)=D(k,s-k)+D(k-1,s-k)，两路径结果一致。
// 答案（unsigned long long 范围内）：379187662194355221
#include <bits/stdc++.h>
using namespace std;

int main() {
    // 两种独立 DP 路径在 scratch_b2022/verify_A.cpp 中互证一致；
    // 本题为结果填空题，提交时只填写下面这个整数。
    unsigned long long ans = 379187662194355221ULL;
    cout << ans << "\n";
    return 0;
}
