// 蓝桥杯 2022 国赛 C/C++ B 组 · I · 齿轮
// 题意：n 个齿轮可任意排序啮合，问能否使最右端转速是最左端的 q_i 倍。
// 关键：相邻啮合 ω_i·r_i = ω_{i+1}·r_{i+1}，链式相乘后望远镜化简，
//       ω_right/ω_left = r_left/r_right，与中间齿轮无关。
// 做法：即判断是否存在两个齿轮半径 x,y 使 x/y=q，亦即 x=q·y。
//       统计半径频次，对每个出现的半径 y，枚举倍数 k，标记可行比值 k。
// 复杂度：预处理 O(R log R)，询问 O(1)；R=2e5。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, Q;
    cin >> n >> Q;

    const int MAXR = 200000;
    vector<int> freq(MAXR + 1, 0);
    for (int i = 0; i < n; i++) {
        int r;
        cin >> r;
        freq[r]++;
    }

    vector<bool> ok(MAXR + 1, false);
    for (int y = 1; y <= MAXR; y++) {
        if (freq[y] == 0) continue;
        for (int k = 1; k * y <= MAXR; k++) {
            if (freq[k * y] > 0) ok[k] = true;
        }
    }

    while (Q--) {
        int q;
        cin >> q;
        if (q == 1) { cout << "YES\n"; continue; }
        cout << (q <= MAXR && ok[q] ? "YES" : "NO") << "\n";
    }
    return 0;
}
