// 蓝桥杯 2025 国赛 C/C++ C 组 · J · 整齐的数
// 洛谷 P12884  https://www.luogu.com.cn/problem/P12884
// 题意：统计不超过 n 的非负整数中，相邻数位差的绝对值之和不超过 m 的个数。
// 做法：数位 DP。状态：位置、是否紧贴上界、上一位数字（-1 为首无前导位）、当前差值累计。
// 复杂度 O(len·2·10·m·10)，n ≤ 1e18，m ≤ 200。
#include <bits/stdc++.h>
using namespace std;

string s;
long long m;
int len;
long long memo[20][2][11][201];

long long dfs(int pos, int tight, int last, int cost) {
    if (cost > m) return 0;
    if (pos == len) return 1;
    int li = last + 1;
    if (memo[pos][tight][li][cost] != -1) return memo[pos][tight][li][cost];

    long long res = 0;
    int up = tight ? (s[pos] - '0') : 9;
    for (int d = 0; d <= up; ++d) {
        int ncost = cost + (last == -1 ? 0 : abs(d - last));
        int nlast = (last == -1 && d == 0) ? -1 : d;
        res += dfs(pos + 1, tight && (d == up), nlast, ncost);
    }
    return memo[pos][tight][li][cost] = res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> s >> m;
    len = (int)s.size();
    memset(memo, -1, sizeof(memo));
    cout << dfs(0, 1, -1, 0) << "\n";
    return 0;
}
