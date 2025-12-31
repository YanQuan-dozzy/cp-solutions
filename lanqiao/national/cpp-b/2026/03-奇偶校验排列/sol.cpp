// 蓝桥杯 2026 国赛 C/C++ B 组 · C · 奇偶校验排列
// 组别：C/C++ B 组
// 洛谷 P16795  https://www.luogu.com.cn/problem/P16795
// 题意：给定长度 n-1 的 0/1 校验串，构造 1..n 的排列，使相邻差值奇偶性恰好匹配；
//       多解时输出字典序最小，无解输出 -1。
// 做法：校验串只决定每个位置上数字的奇偶性（1 表示奇偶翻转，0 表示保持）；
//       奇偶位所需个数必须与 1..n 中奇数、偶数个数一致，否则无解。
//       奇偶性确定后，从左到右贪心填入当前最小的对应奇偶性未用数字即可得到字典序最小排列。
// 复杂度：O(n)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    string s;
    cin >> n >> s;

    // par[i] = 1 表示该位置必须放奇数，0 表示偶数；先假设首位为奇数。
    vector<int> par(n, 1);
    for (int i = 0; i + 1 < n; ++i) {
        if (s[i] == '1') par[i + 1] = par[i] ^ 1;
        else par[i + 1] = par[i];
    }

    int oddCnt = count(par.begin(), par.end(), 1);
    int needOdd = (n + 1) / 2;  // 1..n 中奇数个数
    if (oddCnt != needOdd) {
        // 整体奇偶翻转后再核对一次（首位也可以假设为偶数）。
        for (int &x : par) x ^= 1;
        oddCnt = n - oddCnt;
    }
    if (oddCnt != needOdd) {
        cout << -1 << '\n';
        return 0;
    }

    vector<int> ans(n);
    int nextOdd = 1, nextEven = 2;
    for (int i = 0; i < n; ++i) {
        if (par[i] == 1) {
            ans[i] = nextOdd;
            nextOdd += 2;
        } else {
            ans[i] = nextEven;
            nextEven += 2;
        }
    }

    for (int i = 0; i < n; ++i) {
        cout << ans[i] << (i + 1 == n ? '\n' : ' ');
    }
    return 0;
}
