// 蓝桥杯 2024 省赛 C/C++ B 组 · E · 宝石组合
//
// 题意：从 N 个数（H_i ≤ 1e5）里选三个 a,b,c，使
//       S = H_a H_b H_c · LCM(a,b,c) / (LCM(a,b) LCM(a,c) LCM(b,c)) 最大，
//       并列时输出升序后字典序最小的三元组。
// 做法：恒等式 LCM(a,b)LCM(a,c)LCM(b,c) = a·b·c·LCM(a,b,c) / gcd(a,b,c)，
//       代入得 S = gcd(H_a,H_b,H_c)。于是从大到小枚举 g，第一个"至少有 3 个数是 g 的倍数"
//       的 g 即为最大 gcd（若这三个数还有更大的公因子 g'，则 g' 早就被选中，矛盾），
//       且取 g 的倍数里最小的三个即为字典序最小的最优方案。
// 复杂度：O(H log H)。（调和级数算倍数个数）
#include <bits/stdc++.h>
using namespace std;

const int MAXV = 100000;
int freq[MAXV + 2];
int cnt[MAXV + 2];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    int mx = 0;
    for (int i = 0; i < n; i++) {
        int h;
        scanf("%d", &h);
        freq[h]++;
        if (h > mx) mx = h;
    }

    for (int g = 1; g <= mx; g++)               // cnt[g]：有多少个 H_i 是 g 的倍数
        for (int m = g; m <= mx; m += g)
            cnt[g] += freq[m];

    for (int g = mx; g >= 1; g--) {
        if (cnt[g] < 3) continue;
        vector<int> pick;                       // 取 g 的倍数中最小的三个
        for (int m = g; m <= mx && (int)pick.size() < 3; m += g) {
            for (int t = 0; t < freq[m] && (int)pick.size() < 3; t++) pick.push_back(m);
        }
        printf("%d %d %d\n", pick[0], pick[1], pick[2]);
        return 0;
    }
    return 0;
}
