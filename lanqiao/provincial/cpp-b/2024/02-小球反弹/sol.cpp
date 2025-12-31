// 蓝桥杯 2024 省赛 C/C++ B 组 · B · 小球反弹
//
// 题意：343720 × 233333 的矩形，从左顶点出发，速度分量比 dx:dy = 15:17，镜面反弹，
//       求第一次回到左上角顶点时走过的总路程（保留两位小数）。
// 做法：把反射展开成直线：两方向各自独立地"往返 2W / 2H 才是回到同一条边"。
//       设参数 t（路程 = t*sqrt(15^2+17^2)，因为位移为 (15t, 17t)），
//       回到左上角 ⟺ 15t 是 2W 的倍数且 17t 是 2H 的倍数
//       ⟹ t ≡ 0 (mod 2W/gcd(2W,15)), t ≡ 0 (mod 2H/gcd(2H,17))，取二者 lcm 即最小 t。
// 复杂度：O(log) 求 gcd。
// 答案：1100325199.77
#include <bits/stdc++.h>
using namespace std;

int main() {
    const long long W = 343720, H = 233333;   // 长、宽
    const long long DX = 15, DY = 17;

    long long A = 2 * W, B = 2 * H;                       // 一次完整往返的跨度
    long long m1 = A / __gcd(A, DX);                      // t 需是 m1 的倍数
    long long m2 = B / __gcd(B, DY);                      // t 需是 m2 的倍数
    long long t = m1 / __gcd(m1, m2) * m2;                // 最小公倍数

    long double s = sqrtl((long double)(DX * DX + DY * DY)) * (long double)t;
    printf("%.2Lf\n", s);
    return 0;
}
