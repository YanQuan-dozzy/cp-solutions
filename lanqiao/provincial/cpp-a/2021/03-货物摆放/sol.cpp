// 蓝桥杯 2021 省赛 C/C++ A 组 · C · 货物摆放（结果填空）
// 题意：n = 2021041820210418，求有序三元组 (L, W, H) 使 L*W*H = n 的个数（长宽高有顺序）。
// 做法：先筛出 n 的全部约数放进数组 D；再枚举 a, b ∈ D，若 a | n 且 b | (n/a)，
//       则 c = n/(a*b) 唯一确定，计数 +1。等价于对每个 a 统计 n/a 的有序因子对数。
// 复杂度：O(sqrt(n) + |D|^2)，|D| 为约数个数。答案 2430。
#include <bits/stdc++.h>
using namespace std;

int main() {
    const long long n = 2021041820210418LL;
    vector<long long> D;
    for (long long i = 1; i * i <= n; ++i)
        if (n % i == 0) {
            D.push_back(i);
            if (i != n / i) D.push_back(n / i);
        }
    long long cnt = 0;
    for (long long a : D) {
        long long r = n / a;
        for (long long b : D)
            if (r % b == 0) ++cnt;
    }
    cout << cnt << '\n';
    return 0;
}
