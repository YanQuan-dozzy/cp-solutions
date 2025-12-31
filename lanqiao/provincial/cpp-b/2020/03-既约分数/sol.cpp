// 蓝桥杯 2020 省赛 B 组（第二场）B · 既约分数
//
// 题意：分子、分母都取 1..2020 的整数，问有多少个分数 a/b 满足 gcd(a,b)=1。
//
// 推导：
//   固定分母 b，分子 a < b 且与 b 互质的个数恰为欧拉函数 phi(b)；
//   a = b 时只有 1/1 一个（gcd=1）；
//   a > b 的部分与 a < b 完全对称（a/b 与 b/a 同为既约）。
//   故答案 = 1 + 2 * sum_{b=2}^{2020} phi(b)。
//
// 欧拉函数用埃氏筛递推：phi[i] 初值 i，对每个质数 p 把其倍数乘 (1 - 1/p)。
// 复杂度 O(n log log n)。答案：2481215
#include <bits/stdc++.h>
using namespace std;

int main() {
    const int n = 2020;
    vector<int> phi(n + 1);
    for (int i = 0; i <= n; ++i) phi[i] = i;
    for (int i = 2; i <= n; ++i)
        if (phi[i] == i)                        // i 是质数
            for (int j = i; j <= n; j += i)
                phi[j] -= phi[j] / i;

    long long sum = 0;
    for (int b = 2; b <= n; ++b) sum += phi[b];
    cout << 1 + 2 * sum << '\n';
    return 0;
}
