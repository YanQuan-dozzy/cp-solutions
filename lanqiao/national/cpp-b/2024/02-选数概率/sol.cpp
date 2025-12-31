// 蓝桥杯 2024 国赛 C/C++ B 组 · B · 选数概率
// 题意：数组有 a 个 1、b 个 2、c 个 3，已知 P12=517/2091、P23=2632/10455、P13=308/2091，
//       求使 a+b+c 最小的 (a,b,c)。
// 做法（程序内为暴力互证路径）：枚举 a,b,c，对 C(N,2) 约分后逐一比对三个分数，取 N 最小者。
// 比例推导路径：b/c=517/308=47/28，a/c=(517/2091)/(2632/10455)=55/56，
//       即 a:b:c=55:94:56，代入 P12 解得 k=1，即 55,94,56。结果填空，答案 55,94,56。
#include <bits/stdc++.h>
using namespace std;

int gcd(int a, int b) { return b == 0 ? a : gcd(b, a % b); }

// 检查 num/den 约分后是否等于 tn/td
bool fracEq(int num, int den, int tn, int td) {
    int g = gcd(num, den);
    return num / g == tn && den / g == td;
}

int main() {
    int bestA = -1, bestB = -1, bestC = -1, bestN = INT_MAX;
    for (int a = 1; a <= 200; ++a) {
        for (int b = 1; b <= 200; ++b) {
            for (int c = 1; c <= 200; ++c) {
                int N = a + b + c;
                int D = N * (N - 1) / 2;
                if (fracEq(a * b, D, 517, 2091) &&
                    fracEq(b * c, D, 2632, 10455) &&
                    fracEq(a * c, D, 308, 2091)) {
                    if (N < bestN) {
                        bestN = N;
                        bestA = a;
                        bestB = b;
                        bestC = c;
                    }
                }
            }
        }
    }
    cout << bestA << "," << bestB << "," << bestC << "\n";
    return 0;
}
