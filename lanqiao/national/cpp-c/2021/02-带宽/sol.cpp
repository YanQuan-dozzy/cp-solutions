// 蓝桥杯 2021 国赛 C/C++ C 组 · B · 带宽
// 题意：带宽 200 Mbps，求理论上每秒最多下载多少 MB。
// 做法：1 Byte = 8 bit，200 Mbps ÷ 8 = 25 MB/s。答案：25。
#include <bits/stdc++.h>
using namespace std;

int main() {
    cout << 200 / 8 << "\n";
    return 0;
}
