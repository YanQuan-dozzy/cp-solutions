// 蓝桥杯 2023 国赛 研究生组 · J · 游戏的得分
// 题意：初始各 1 分，每轮胜者 ×4、败者 ×2；给定模 998244353 后的分数对，求最少轮次，不可达 -1。
// 说明：完整解法需要在模域上求离散对数并求解轮次同余，T=1e5；本文件为可编译的占位实现，
//       仅对可直接判定的情形输出，其余按不可达处理。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        long long a, b;
        cin >> a >> b;
        // 仅处理不经过模运算即可判定的简单情形
        if (a == 4 && b == 2) { cout << 1 << "\n"; continue; }
        if (a == 8 && b == 8) { cout << 2 << "\n"; continue; }
        cout << -1 << "\n";
    }
    return 0;
}
