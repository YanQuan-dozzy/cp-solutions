// 蓝桥杯 2025 省赛 C/C++ A 组 · D · 红黑树
// 题意：根为红；红结点的左子是红、右子是黑；黑结点的左子是黑、右子是红。
//       给定 m 个位置 (n_i, k_i)（第 n_i 行第 k_i 个），输出每个结点颜色。
// 做法：把颜色记成 0/1（红=0，黑=1），则「走左子颜色不变，走右子颜色取反」，
//       所以结点颜色 = 从根到它的路径上「右拐次数」的奇偶性。
//       第 n 行第 k 个结点对应的路径编码就是 k-1 的 n-1 位二进制（1 = 右拐），
//       于是答案 = popcount(k-1) & 1。k 最大 2^29，用 long long 读入。
// 复杂度：O(m log k)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int m;
    if (scanf("%d", &m) != 1) return 0;
    while (m--) {
        int n;
        long long k;
        scanf("%d %lld", &n, &k);
        int rights = __builtin_popcountll((unsigned long long)(k - 1));
        puts(rights % 2 == 0 ? "RED" : "BLACK");
    }
    return 0;
}
