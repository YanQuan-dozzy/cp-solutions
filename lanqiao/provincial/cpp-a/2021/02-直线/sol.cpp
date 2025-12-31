// 蓝桥杯 2021 省赛 C/C++ A 组 · B · 直线（结果填空）
// 题意：给定 20 x 21 个整点 (x, y)，0 <= x < 20、0 <= y < 21，问这些点共确定多少条不同的直线。
// 做法：枚举所有点对，把过两点的直线化为最简整数三元组 (A, B, C)：A*x + B*y + C = 0，
//       统一符号（A > 0，或 A = 0 且 B > 0）后放入 set 去重，集合大小即答案。
// 复杂度：O(P^2 log P)，P = 420 个点。答案 40257。
#include <bits/stdc++.h>
using namespace std;

int main() {
    set<array<long long, 3>> lines;
    for (int x1 = 0; x1 < 20; ++x1)
        for (int y1 = 0; y1 < 21; ++y1)
            for (int x2 = 0; x2 < 20; ++x2)
                for (int y2 = 0; y2 < 21; ++y2) {
                    if (x1 == x2 && y1 == y2) continue;
                    long long A = y1 - y2;
                    long long B = x2 - x1;
                    long long C = (long long)x1 * y2 - (long long)x2 * y1;
                    long long g = gcd(gcd(llabs(A), llabs(B)), llabs(C));
                    A /= g, B /= g, C /= g;
                    if (A < 0 || (A == 0 && B < 0)) A = -A, B = -B, C = -C;
                    lines.insert({A, B, C});
                }
    cout << lines.size() << '\n';
    return 0;
}
