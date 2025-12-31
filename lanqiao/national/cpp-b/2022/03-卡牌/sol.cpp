// 蓝桥杯 2022 国赛 C/C++ B 组 · C · 卡牌
// 题意：n 种牌各有 a_i 张，空白牌共 m 张，第 i 种最多手写 b_i 张；求最多凑出多少套牌（每套各 1 张）。
// 做法：二分套数 x。判断 x 套是否可行：第 i 种缺口 max(0,x-a_i)，
//       若 a_i+b_i<x 则不可行；缺口总和 ≤ m 则可行。
// 复杂度：O(n log(maxA+maxB))，n≤2e5；m 可达 n^2，缺口和用 long long。
#include <bits/stdc++.h>
using namespace std;

int n;
long long m;
vector<int> a, b;

// 判断能否凑出 x 套牌
bool check(long long x) {
    long long need = 0;
    for (int i = 0; i < n; i++) {
        if (a[i] >= x) continue;            // 已有牌足够
        if ((long long)a[i] + b[i] < x) return false; // 手写上限也补不齐
        need += x - a[i];
        if (need > m) return false;          // 空白牌不够
    }
    return need <= m;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    a.resize(n);
    b.resize(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int i = 0; i < n; i++) cin >> b[i];

    long long lo = 0, hi = 0;
    for (int i = 0; i < n; i++) hi = max(hi, (long long)a[i] + b[i]);
    while (lo < hi) {
        long long mid = (lo + hi + 1) / 2;
        if (check(mid)) lo = mid;
        else hi = mid - 1;
    }
    cout << lo << "\n";
    return 0;
}
