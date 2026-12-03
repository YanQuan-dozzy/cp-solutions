// 蓝桥杯 2024 国赛 C/C++ A 组 · B · 儿童节快乐（题号 20116，洛谷 P10576）
// 结果填空题。设 K = 10120300500，条件为 n+K = u²、n−K = v²。
// 两式相减：u² − v² = 2K = 20240601000，即 (u−v)(u+v) = 2K。
// 枚举 2K 的因子对 (d1, d2)（d1 ≤ d2）：两因子须同奇偶，否则 u、v 不是整数；
// 此时 u = (d1+d2)/2，v = (d2−d1)/2，n = u² − K，把所有合法 n 累加。
// 2K = 2³·3·5³·1493·4519，共 32 组合法因子对。
// 精确答案约 3.70×10¹⁹，超出 2⁶⁴−1；平台答案文件按 unsigned 64 位累加的自然环绕
// （即答案对 2⁶⁴ 取模，输出低 64 位）。这里先用 __int128 精确求和便于互证，
// 输出时强转 unsigned long long，得到与判题机一致的低 64 位。
#include <bits/stdc++.h>
using namespace std;

using i128 = __int128_t;

int main() {
    const i128 K = 10120300500;
    const i128 M = 2 * K;  // 20240601000
    i128 exact = 0;         // 精确累加（互证用，不直接输出）

    for (i128 d1 = 1; d1 * d1 <= M; ++d1) {
        if (M % d1 != 0) continue;
        i128 d2 = M / d1;
        if ((d1 + d2) % 2 != 0) continue;  // 同奇偶才使 u、v 为整数
        i128 u = (d1 + d2) / 2;
        i128 v = (d2 - d1) / 2;
        exact += u * u - K;                  // n = u² − K = v² + K
    }

    // 平台按 unsigned 64 位环绕：输出精确值对 2⁶⁴ 取模后的低 64 位
    unsigned long long ans = (unsigned long long)exact;
    cout << ans << '\n';
    return 0;
}
