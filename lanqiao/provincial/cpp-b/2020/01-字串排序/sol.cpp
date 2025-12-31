// 蓝桥杯 2020 省赛 B 组 A · 字串排序
//
// 题意：找长度最短、其次字典序最小的、仅含小写字母的字符串，使冒泡排序正好交换 V 次。
//   冒泡排序的最少交换次数 = 逆序对数（相邻交换的逆序数），所以要求逆序对恰好为 V。
// 做法：先求最短长度 L（长度为 L 时逆序对最大值为 M(L)：L<=26 用 L 个不同字母 M=C(L,2)；
//   L>26 时把 L 均摊到 26 个字母上 M=(L^2-Sum(c_i^2))/2），再逐位贪心：
//   每位从小到大试字符，用"可行性判定"（剩余 r 个自由位置最多还能凑出多少逆序对，
//   用凹的边际收益贪心分配字母得到）检查能否恰好凑够剩余逆序对 V-剩余。
// 复杂度：O(L * 26 * (26L + 26r))，L<=150（V=1e4 时 L=145），毫秒级。
#include <bits/stdc++.h>
using namespace std;

int V;

// 长度为 L 的字符串最多有多少逆序对
long long maxInvOfLen(int L) {
    if (L <= 26) return 1LL * L * (L - 1) / 2;
    int q = L / 26, k = L % 26;  // k 个字母出现 q+1 次，其余 q 次
    return (1LL * L * L - (1LL * k * (q + 1) * (q + 1) + 1LL * (26 - k) * q * q)) / 2;
}

// 前缀已定、后面还有 r 个自由位置时，剩余逆序对 R 能否恰好凑出。
// 设后缀多重集各字母出现次数 c_v，P_v = 前缀中严格大于字母 v 的字符个数，则
//   前缀与后缀构成的逆序对 = sum(P_v * c_v)，后缀内部最多 = (r^2 - sum(c_v^2)) / 2，
// 两者相加即为该多重集能贡献的最大值；因为相邻交换可以让逆序对数取遍 [0, 最大值]，
// 所以只需判断 R 不超过所有多重集的最大值（该最大值关于 c_v 是凹的，按边际收益贪心分配即得）。
bool feasible(const vector<int> &pre, int r, long long R) {
    if (R < 0) return false;
    int P[26] = {0};
    for (int v = 0; v < 26; ++v) {
        int cnt = 0;
        for (int c : pre)
            if (c > v) ++cnt;
        P[v] = cnt;
    }
    long long c[26] = {0};
    for (int it = 0; it < r; ++it) {  // 最大化 2*G = 2*sum(P_v*c_v) + r^2 - sum(c_v^2)
        int best = 0;
        long long bestMarg = LLONG_MIN;
        for (int v = 0; v < 26; ++v) {
            long long marg = 2LL * P[v] - 2 * c[v] - 1;  // 第 c[v]+1 个该字母的边际收益
            if (marg > bestMarg) bestMarg = marg, best = v;
        }
        ++c[best];
    }
    long long sumPC = 0, sumSq = 0;
    for (int v = 0; v < 26; ++v) sumPC += P[v] * c[v], sumSq += c[v] * c[v];
    long long bestTotal = sumPC + (1LL * r * r - sumSq) / 2;
    return R <= bestTotal;
}

int main() {
    if (scanf("%d", &V) != 1) return 0;
    int L = 1;
    while (maxInvOfLen(L) < V) ++L;  // 最短长度

    vector<int> pre;
    long long invIn = 0;  // 已确定部分内部的逆序对数
    for (int p = 0; p < L; ++p) {
        for (int c = 0; c < 26; ++c) {  // 字典序最小：从小到大试
            long long add = 0;
            for (int x : pre)
                if (x > c) ++add;
            long long R = V - invIn - add;
            if (R < 0) continue;
            pre.push_back(c);
            if (feasible(pre, L - p - 1, R)) {
                invIn += add;
                break;
            }
            pre.pop_back();
        }
    }
    string ans;
    for (int c : pre) ans += char('a' + c);
    printf("%s\n", ans.c_str());
    return 0;
}
