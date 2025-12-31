// 蓝桥杯 2020 省赛第二场 C/C++ A 组 F · 完美平方数
//
// 题意：X 是完全平方数且每一位数字都属于 {0,1,4,9} 时称完美平方数，求第 2020 个（0 是第 1 个）。
// 做法：直接枚举平方根 m 太大（答案 ≈ 4.9e20，m ≈ 7e10）。改按 m 的低位向高位 DFS：
//       固定 m 的低 k 位后，x = m^2 的第 k 位也随之确定，不合法就剪枝；
//       m 取 11 位（保证 x < 1e22 已覆盖答案），凑满 11 位再检查 x 剩下的高位。
//       收集所有候选后排序，取第 2020 个。
// 复杂度：约 2e7 个搜索结点 + 排序，答案 491499994440019919104。
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef __int128 lll;

static const int M = 11;  // m 的位数，x < 10^22
static ull P10[20];
static vector<lll> found_;

static inline bool digitOk(int d) { return d == 0 || d == 1 || d == 4 || d == 9; }

static bool allDigitOk(ull v) {
    while (v) {
        if (!digitOk((int)(v % 10))) return false;
        v /= 10;
    }
    return true;
}

// k：m 的低 k 位已确定；m：这 k 位的数值
static void dfs(int k, ull m) {
    if (k == M) {
        lll x = (lll)m * m;
        // 低 M 位在搜索中已检查过，这里检查高位
        ull hi = (ull)(x / (lll)P10[M]);
        if (allDigitOk(hi)) found_.push_back(x);
        return;
    }
    lll x = (lll)m * m;
    int base = (int)((x / (lll)P10[k]) % 10);  // m^2 的第 k 位
    int m5 = (int)(m % 5);
    for (int d = 0; d < 10; ++d) {
        // 新位 d 使 (m + d*10^k)^2 的第 k 位变成 base + 2*m*d（k=0 时多出 d^2）
        int bit = (base + 2 * m5 * d + (k == 0 ? d * d : 0)) % 10;
        if (!digitOk(bit)) continue;
        dfs(k + 1, m + (ull)d * P10[k]);
    }
}

static string toString(lll v) {
    if (v == 0) return "0";
    string s;
    while (v) {
        s += char('0' + (int)(v % 10));
        v /= 10;
    }
    reverse(s.begin(), s.end());
    return s;
}

int main() {
    P10[0] = 1;
    for (int i = 1; i < 20; ++i) P10[i] = P10[i - 1] * 10;
    dfs(0, 0);
    sort(found_.begin(), found_.end());
    cout << toString(found_[2019]) << '\n';
    return 0;
}
