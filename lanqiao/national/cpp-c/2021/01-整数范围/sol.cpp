// 蓝桥杯 2021 国赛 C/C++ C 组 · A · 整数范围
// 做法：8 位二进制表示非负整数，每一位都取 1 时最大，即 2^8 - 1。
// 答案：255。
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long ans = (1LL << 8) - 1;  // 8 位全 1
    cout << ans << "\n";
    return 0;
}
