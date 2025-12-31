// 蓝桥杯 2022 国赛 C/C++ B 组 · B · 钟表
// 题意：12 小时制钟表，A 为分针-时针夹角（≤180），B 为分针-秒针夹角（≤180），
//       满足 A=2B，0≤s≤6，0≤f<60，0≤m<60，求一个非 0 时 0 分 0 秒的解。
// 做法：枚举 s/f/m，角度按 1/120 度为单位取整数（避免浮点误差），
//       两针夹角 = min(|差|, 360*120-|差|)，检验 A==2B 后输出第一组非零解。
// 答案：4 48 0（暴力枚举与角度公式推导互证；除 0:0:0 外唯一解）。
#include <bits/stdc++.h>
using namespace std;

const int MOD = 360 * 120; // 一圈 43200 个单位

// 计算两针夹角（单位：1/120 度）
int angle(int x, int y) {
    int d = abs(x - y) % MOD;
    return min(d, MOD - d);
}

int main() {
    for (int s = 0; s <= 6; s++) {
        for (int f = 0; f < 60; f++) {
            for (int m = 0; m < 60; m++) {
                int sec = 720 * m;               // 秒针角度（1/120 度）
                int min = 720 * f + 12 * m;      // 分针角度
                int hr  = 3600 * s + 60 * f + m; // 时针角度
                int A = angle(min, hr);
                int B = angle(min, sec);
                if (A == 2 * B && !(s == 0 && f == 0 && m == 0)) {
                    cout << s << " " << f << " " << m << "\n";
                    return 0;
                }
            }
        }
    }
    return 0;
}
