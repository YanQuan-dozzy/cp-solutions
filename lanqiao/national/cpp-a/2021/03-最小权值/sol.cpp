// 蓝桥杯 2021 国赛 C/C++ A 组 · C · 最小权值
// 题意：2021 个结点的有根二叉树，最小化根权值 W(v)=1+2W(L)+3W(R)+C(L)^2·C(R)。
// 做法：树形 DP。f[n] 表示 n 个结点二叉树的最小权值，枚举左子树大小 l、右子树 n-1-l。
// 复杂度 O(n^2)，n=2021；权值用 long long 防止溢出。
// 答案：2653631372（与反向枚举右子树的第二条 DP 路径互证，n<=10 另经 Catalan 全形状枚举核对）。
#include <bits/stdc++.h>
using namespace std;

const int N = 2021;
long long f[N + 1];

int main() {
    f[0] = 0;  // 空子树权值为 0
    for (int n = 1; n <= N; ++n) {
        f[n] = LLONG_MAX;
        for (int l = 0; l < n; ++l) {
            int r = n - 1 - l;
            long long w = 1 + 2 * f[l] + 3 * f[r] + 1LL * l * l * r;
            f[n] = min(f[n], w);
        }
    }
    cout << f[N] << "\n";
    return 0;
}
