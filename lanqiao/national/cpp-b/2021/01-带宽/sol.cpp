// 蓝桥杯 2021 国赛 C/C++ B 组 · A · 带宽
// 题意：带宽 200 Mbps，求理论上每秒最多下载多少 MB。
// 做法：1 Byte = 8 bit，200 Mbps ÷ 8 = 25 MB/s。
// 答案：25（单位 MB/s）。
#include <bits/stdc++.h>
using namespace std;

int main() {
    // 200 Mbps = 200/8 MB/s
    cout << 200 / 8 << "\n";
    return 0;
}
