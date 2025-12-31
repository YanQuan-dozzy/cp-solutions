// 蓝桥杯 2020 省赛第二场 C/C++ A 组 C · 合并检测
//
// 题意：感染率 1%，即 100 人中平均 1 例阳性。每人一组要 100 个试剂盒；
//       k 人一组时组数为 ceil(100/k)，含阳性者的那组要 k+1 盒，其余组各 1 盒。
// 做法：枚举 k = 1..100，算总盒数 ceil(100/k) + k，取最小者。
// 复杂度：O(100)，答案 10（此时 20 盒）。
#include <bits/stdc++.h>
using namespace std;

int main() {
    const int n = 100;  // 1% 感染率 -> 100 人里 1 例阳性
    int best = INT_MAX, bestK = 0;
    for (int k = 1; k <= n; ++k) {
        int groups = (n + k - 1) / k;  // 组数
        int kits = groups + k;         // 阳性组 k+1 盒，其余组各 1 盒
        if (kits < best) {
            best = kits;
            bestK = k;
        }
    }
    cout << bestK << '\n';
    return 0;
}
