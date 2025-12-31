// 蓝桥杯 2023 省赛 C/C++ B 组 G · 子串简写
//
// 题意：给定 S、c1、c2 和 K，统计以 c1 开头、c2 结尾且长度 >= K 的子串个数。
// 做法：设 suf[i] = S[i..n-1] 中 c2 的个数。枚举左端点 i（S[i] == c1），右端点 j 需满足 j >= i + K - 1，
//   贡献为 suf[i + K - 1]（越界则为 0）。复杂度 O(|S|)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int K;
    string S;
    char c1, c2;
    if (!(cin >> K >> S >> c1 >> c2)) return 0;
    int n = S.size();
    vector<long long> suf(n + 2, 0);
    for (int i = n - 1; i >= 0; --i) suf[i] = suf[i + 1] + (S[i] == c2);
    long long ans = 0;
    for (int i = 0; i < n; ++i)
        if (S[i] == c1) {
            int j = i + K - 1;                 // 最短合法右端点
            if (j < n) ans += suf[j];
        }
    cout << ans << '\n';
    return 0;
}
