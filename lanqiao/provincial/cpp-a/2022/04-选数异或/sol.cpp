// 蓝桥杯 2022 省赛 C/C++ A 组 D · 选数异或
//
// 题意：给定长度 n 的数列 A 和非负整数 x，m 次询问 [l,r] 内是否存在两个数异或为 x。
// 做法：对每个位置 i 求 b[i] = i 之前值等于 A[i]^x 的最后一个下标（不存在记 0），
//       令 pre[i] = max(pre[i-1], b[i])。则 [l,r] 存在解 <=> pre[r] >= l：
//       若 pre[r] >= l 说明某对异或为 x 的下标 (pre[r], j<=r) 都落在区间内；
//       反之若区间内有解 (p,q)，则 b[q] >= p >= l，故 pre[r] >= l。
//       值域 < 2^20，用数组 last[值] 存最后出现位置，O(1) 查前驱。
// 复杂度：O(n + m + 2^20)。
#include <bits/stdc++.h>
using namespace std;

const int MAXV = 1 << 20;
int last[MAXV];   // last[v] = 值 v 最后一次出现的下标（0 表示没出现）
int pre[100005];

int main() {
    int n, m, x;
    scanf("%d %d %d", &n, &m, &x);
    int best = 0;
    for (int i = 1; i <= n; ++i) {
        int a;
        scanf("%d", &a);
        int need = a ^ x;                    // a 要配对的数
        if (need < MAXV && last[need] > best) best = last[need];
        pre[i] = best;
        last[a] = i;
    }
    while (m--) {
        int l, r;
        scanf("%d %d", &l, &r);
        puts(pre[r] >= l ? "yes" : "no");
    }
    return 0;
}
