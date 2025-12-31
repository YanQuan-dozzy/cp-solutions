// 蓝桥杯 2023 省赛 C/C++ C 组 · E · 翻转
//
// 题意：每次可把子串 010 变 000、101 变 111（即把长度 1 的中间段翻转成两侧的颜色）。
//       多组询问，求把 S 变成 T 的最少操作次数，不可能输出 -1。
// 做法：对 S、T 各做游程编码。翻转一个「长度为 1 的内部 run」会把它并进两侧同色 run，
//       因此 S 的 run 序列要按顺序切分成若干段，每段对应 T 的一个 run：
//         - 段首、段尾色值都等于 T 该 run 的色值（段长必须为奇数）；
//         - 段内所有 run 的长度之和等于 T 该 run 的长度；
//         - 段内「奇数偏移」的 run 是被翻转的，长度必须恰为 1。
//       每翻转一个 run 只需 1 次操作，答案 = (S 的 run 数 - T 的 run 数) / 2。
// 复杂度：O(|S| + |T|)
#include <bits/stdc++.h>
using namespace std;

static vector<pair<char, int>> rle(const string& s) {
    vector<pair<char, int>> r;
    for (char c : s) {
        if (!r.empty() && r.back().first == c) ++r.back().second;
        else r.push_back({c, 1});
    }
    return r;
}

static long long solve(const string& T, const string& S) {
    auto a = rle(T), b = rle(S);
    int na = (int)a.size(), nb = (int)b.size();
    if (na > nb || ((nb - na) & 1)) return -1;
    int i = 0;
    for (int k = 0; k < na; ++k) {
        int p = i;
        if (p >= nb || b[p].first != a[k].first) return -1;
        long long sum = 0;
        int q = p - 1;
        while (sum < a[k].second) {
            ++q;
            if (q >= nb) return -1;
            if (((q - p) & 1) && b[q].second != 1) return -1;   // 被翻转的 run 长度必须为 1
            sum += b[q].second;
            if (sum > a[k].second) return -1;
        }
        if (((q - p) & 1) || b[q].first != a[k].first) return -1;
        i = q + 1;
    }
    if (i != nb) return -1;
    return (nb - na) / 2;
}

int main() {
    int D;
    if (scanf("%d", &D) != 1) return 0;
    while (D--) {
        string T, S;
        cin >> T >> S;
        printf("%lld\n", solve(T, S));
    }
    return 0;
}
