// 蓝桥杯 2022 国赛 C/C++ C 组 · A · 斐波那契与 7
// 题意：F1=F2=1，统计第 1..202202011200 项中个位为 7 的项数。
// 做法：斐波那契个位模 10 的周期为 60（Pisano 周期），先算一个周期内个位为 7 的个数，
//       再按整周期倍数累加，最后处理余数段。答案：26960268160。
#include <bits/stdc++.h>
using namespace std;

int main() {
    const long long N = 202202011200LL;
    int x = 0, y = 1;
    vector<int> per;
    for (int i = 0; i < 60; ++i) {
        per.push_back(y);
        int z = (x + y) % 10;
        x = y; y = z;
    }
    long long hit = 0;
    for (int v : per) if (v == 7) ++hit;

    long long ans = (N / 60) * hit;
    for (long long i = 1; i <= N % 60; ++i)
        if (per[(i - 1) % 60] == 7) ++ans;
    cout << ans << "\n";
    return 0;
}
