// 蓝桥杯 2026 省赛 研究生组 · L · 小蓝的序列
//
// 题意：好序列形如 x,y,x,y,... 且 x != y。每次可改任意一个元素，求最少修改次数。
// 做法：奇数位最终必须全相等（记为 x），偶数位最终全相等（记为 y），x != y。
//       统计奇数位、偶数位上各值出现次数，取「个数之和」的最大值，答案 = n - 该最大值；
//       若两侧最优值相同，则要退而取次优之一。
// 复杂度：O(n + 值域)
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    const int MAXA = 1000000;
    vector<int> odd(MAXA + 1, 0), even(MAXA + 1, 0);
    for (int i = 1; i <= n; ++i) {
        int x;
        scanf("%d", &x);
        if (i & 1) ++odd[x]; else ++even[x];
    }
    // 各自取最大值与次大值（次大值要求是不同的值）
    int ox1 = 0, oc1 = -1, oc2 = -1;
    for (int v = 0; v <= MAXA; ++v) {
        if (odd[v] > oc1) { oc2 = oc1; oc1 = odd[v]; ox1 = v; }
        else if (odd[v] > oc2) oc2 = odd[v];
    }
    int ey1 = 0, ec1 = -1, ec2 = -1;
    for (int v = 0; v <= MAXA; ++v) {
        if (even[v] > ec1) { ec2 = ec1; ec1 = even[v]; ey1 = v; }
        else if (even[v] > ec2) ec2 = even[v];
    }
    int best;
    if (ox1 != ey1) best = oc1 + ec1;
    else best = max(oc1 + ec2, oc2 + ec1);
    if (best < 0) best = 0;
    printf("%d\n", n - best);
    return 0;
}
