// 蓝桥杯 2022 国赛 C/C++ B 组 · I · 齿轮
// 题意：n 个齿轮可任意排序啮合，问能否使最右端转速是最左端的 q_i 倍。
// 物理关系：相邻啮合 ω_i·r_i = ω_{i+1}·r_{i+1}，链式相乘望远镜化简，
//           ω_right / ω_left = r_left / r_right，与中间齿轮无关。
// 判定：即是否存在两只不同的齿轮，半径 x、y 满足 x/y = q，亦即 x = q·y。
// 边界 q=1：要求首尾两只齿轮半径相同；n=1 时同一齿轮首尾重合，恒为 YES；
//           n≥2 时必须有某个半径出现至少两次。
// 复杂度：预处理枚举倍数 O(R log R)，每个询问 O(1)；R = 2e5。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, Q;
    cin >> n >> Q;

    const int MAXR = 200000;
    vector<int> freq(MAXR + 1, 0);
    for (int i = 0; i < n; ++i) {
        int r;
        cin >> r;
        freq[r]++;
    }

    // ok[k]：是否存在两只不同齿轮，半径之比为 k（k ≥ 2）
    vector<bool> ok(MAXR + 1, false);
    for (int y = 1; y <= MAXR; ++y) {
        if (freq[y] == 0) continue;
        for (long long k = 2; k * y <= MAXR; ++k) {
            if (freq[(int)(k * y)] > 0) ok[(int)k] = true;
        }
    }

    // q=1 的特殊情形：n=1 首尾重合；否则需有重复半径
    bool oneSame = (n == 1);
    if (!oneSame) {
        for (int r = 1; r <= MAXR; ++r) {
            if (freq[r] >= 2) { oneSame = true; break; }
        }
    }

    while (Q--) {
        int q;
        cin >> q;
        if (q == 1) {
            cout << (oneSame ? "YES" : "NO") << "\n";
            continue;
        }
        cout << (q <= MAXR && ok[q] ? "YES" : "NO") << "\n";
    }
    return 0;
}
