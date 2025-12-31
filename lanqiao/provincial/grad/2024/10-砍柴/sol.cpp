// 蓝桥杯 2024 省赛 研究生组 · J · 砍柴
//
// 题意：木头长 x，每步砍掉长度 p（2 <= p <= x 且 p 为质数），换手；轮到谁时 x ∈ {0,1}
//       谁就输。小蓝先手，判断每根木头谁赢（小蓝赢输出 1，否则 0）。
// 做法：x 必败 ⇔ 对所有质数 p <= x，x-p 都必胜。反向标记更省时：
//       从 0 开始递增处理，x 未被标记为必胜即为必败，然后对所有质数 p 标记 x+p 为必胜。
// 复杂度：O(必败态个数 × 质数个数)，实测 1e5 内很快
#include <bits/stdc++.h>
using namespace std;

int main() {
    const int LIM = 100000;
    static char comp[LIM + 1];
    vector<int> primes;
    for (int i = 2; i <= LIM; ++i) {
        if (!comp[i]) {
            primes.push_back(i);
            for (long long j = 1LL * i * i; j <= LIM; j += i) comp[j] = 1;
        }
    }
    static char win[LIM + 1];                     // 0 = 必败（轮到的人输）
    for (int x = 0; x <= LIM; ++x) {
        if (win[x]) continue;                     // 已是必胜态
        for (int p : primes) {
            if (x + p > LIM) break;
            win[x + p] = 1;
        }
    }
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        scanf("%d", &n);
        puts(win[n] ? "1" : "0");
    }
    return 0;
}
