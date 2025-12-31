// 蓝桥杯 2025 国赛 C/C++ B 组 · C · 数字轮盘
// 题意：轮盘先顺时针转 K 次，每次“翻转前 N-1 个 / 翻转除指针外 N-1 个”为一次操作，
//       求最少几次操作恢复初始；不可恢复输出 -1。
// 做法：一次操作等价于把指针相对位置顺时针推进 2 步。设 v=(N-K mod N) mod N 为
//       1 号格当前到指针的距离（逆时针）。每次走 2 步：v 为偶数时 v/2 步；v 为奇数时
//       若 N 为偶数则奇偶性无法翻转，输出 -1，否则绕一圈 (v+N)/2 步。
// 复杂度：O(T)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        long long N, K;
        cin >> N >> K;
        long long v = (N - K % N) % N;
        long long ans;
        if (v % 2 == 0) {
            ans = v / 2;
        } else if ((v + N) % 2 == 0) {
            ans = (v + N) / 2;
        } else {
            ans = -1;
        }
        cout << ans << "\n";
    }
    return 0;
}
