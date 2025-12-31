// 蓝桥杯 2026 省赛 C/C++ B 组 · E · LQ 聚合
//
// 题意：字符串只含 L / Q / ?，把每个 ? 改成 L 或 Q，使「L 在前、Q 在后」的下标对 (i < j) 数量最大。
// 做法：交换论证 —— 若最优解中存在 ? 位置 p 填 Q、且其后 ? 位置 q 填 L，把它俩互换，
//       新增的配对数 = (p,q) 之间的非 ? 字符数 + 1 > 0，矛盾。故最优解一定是「前若干个 ? 填 L、
//       其余 ? 填 Q」，只需枚举这个分割点。
//       从「? 全填 Q」出发，答案 = 每个 Q 前固定 L 的个数之和；把位置 i（?）由 Q 改成 L 时：
//       失去它作为 Q 的贡献 (固定 L 个数 + 它前面 ? 的个数)，换来它右侧每个 Q（固定 Q 与 ? 各算一个）
//       多一个 L 的配对，增量可 O(1) 算出，一次扫描取最大值。
// 复杂度：O(N)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    string s;
    if (!(cin >> n >> s)) return 0;
    vector<long long> preL(n + 1, 0), preW(n + 1, 0);
    vector<long long> sufQ(n + 1, 0), sufW(n + 1, 0);
    for (int i = 0; i < n; ++i) {
        preL[i + 1] = preL[i] + (s[i] == 'L');
        preW[i + 1] = preW[i] + (s[i] == '?');
    }
    for (int i = n - 1; i >= 0; --i) {
        sufQ[i] = sufQ[i + 1] + (s[i] == 'Q');
        sufW[i] = sufW[i + 1] + (s[i] == '?');
    }
    // 初始：所有 ? 都填 Q，每个 Q 位置贡献「它前面的 L 个数」
    long long cur = 0;
    for (int i = 0; i < n; ++i)
        if (s[i] == 'Q' || s[i] == '?') cur += preL[i];
    long long best = cur;
    for (int i = 0; i < n; ++i) {
        if (s[i] != '?') continue;  // 只有 ? 能改，分割点在这里右移一格
        // i 由 Q 变 L：减去它原来的贡献，再加上它右侧每个 Q 多出来的那一个 L
        cur += -(preL[i] + preW[i]) + (sufQ[i + 1] + sufW[i + 1]);
        if (cur > best) best = cur;
    }
    printf("%lld\n", best);
    return 0;
}
