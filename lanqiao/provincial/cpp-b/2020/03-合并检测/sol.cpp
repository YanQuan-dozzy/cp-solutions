// 蓝桥杯 2020 省赛 B 组（第一场）C · 合并检测
//
// 题意：感染率 1%，把 k 个人的样本合并检测。合并结果为阴性时用 1 个试剂盒；
//   为阳性时需把这 k 人各自独立复检，共 1 + k 个。求使试剂盒总数最少的 k。
//
// 做法：按 100 人规模计算期望值（这是官方答案的口径）：
//   分成 ceil(100/k) 组，每组阴性概率 0.99^k，阳性概率 1 - 0.99^k，
//   单组期望试剂盒 = 1 + k * (1 - 0.99^k)，
//   总期望 = ceil(100/k) * (1 + k * (1 - 0.99^k))。
//   枚举 k = 1..100 取最小即可。
// 答案：10
#include <bits/stdc++.h>
using namespace std;

int main() {
    const int N = 100;
    const double p = 0.01;                 // 感染率
    int bestK = 1;
    double best = 1e18;

    for (int k = 1; k <= N; ++k) {
        double neg = pow(1.0 - p, k);      // k 人全为阴性的概率
        double groups = (N + k - 1) / k;   // ceil(N / k)
        double expect = groups * (1.0 + k * (1.0 - neg));
        if (expect < best - 1e-12) { best = expect; bestK = k; }
    }
    printf("%d\n", bestK);
    return 0;
}
