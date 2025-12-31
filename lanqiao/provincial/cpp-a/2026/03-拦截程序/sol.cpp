// 蓝桥杯 2026 省赛 C/C++ A 组 · C · 拦截程序
// 组别：C/C++ A 组
// 洛谷 P16226  https://www.luogu.com.cn/problem/P16226
// 题意：数据包可能在 P_A = V*T 或 P_B = L - V*T。选整数坐标 P 使 max(|P-P_A|, |P-P_B|) 最小，输出该最小值。
// 做法：记 d = |P_A - P_B|。P 取两点的中点最优，代价为 ceil(d / 2)。
//       因为 [P_A, P_B] 内的点代价恒为 d/2 加上到中点的偏移，取最靠中点的整数即可。
// 复杂度：O(1) / 组
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int C;
    if (scanf("%d", &C) != 1) return 0;
    while (C--) {
        ll L, V, T;
        scanf("%lld %lld %lld", &L, &V, &T);
        ll pa = V * T;              // V*T <= L <= 1e12，long long 安全
        ll pb = L - pa;
        ll d = pa > pb ? pa - pb : pb - pa;
        printf("%lld\n", (d + 1) / 2);
    }
    return 0;
}
