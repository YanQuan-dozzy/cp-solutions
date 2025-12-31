// 蓝桥杯 2022 国赛 C/C++ A 组 · B · 排列距离
// 题意：17 个不同字母的全排列中，给定排列 A、B，按字典序排名求环形距离
//       min(|rankA-rankB|, 17!-|rankA-rankB|)。
// 做法：康托展开求每个排列的 0 基排名；字母表为 abcdefghijklnopqr（无 m）。
// 复杂度：O(17²)，排名与 17! 均在 64 位整数范围内。
// 答案：106148357572143
#include <bits/stdc++.h>
using namespace std;

int main() {
    const string alpha = "abcdefghijklnopqr";
    int idx[256];
    for (int i = 0; i < 17; ++i) idx[(unsigned char)alpha[i]] = i;

    unsigned long long fact[18];
    fact[0] = 1;
    for (int i = 1; i <= 17; ++i) fact[i] = fact[i - 1] * i;

    auto rank = [&](const string &s) -> unsigned long long {
        bool used[17] = {};
        unsigned long long r = 0;
        for (int pos = 0; pos < 17; ++pos) {
            int id = idx[(unsigned char)s[pos]];
            int less = 0;
            for (int j = 0; j < id; ++j) if (!used[j]) ++less;
            r += (unsigned long long)less * fact[16 - pos];
            used[id] = true;
        }
        return r;
    };

    string A = "aejcldbhpiogfqnkr";
    string B = "ncfjboqiealhkrpgd";
    unsigned long long rA = rank(A), rB = rank(B);
    unsigned long long diff = rA > rB ? rA - rB : rB - rA;
    unsigned long long ans = min(diff, fact[17] - diff);
    cout << ans << '\n';
    return 0;
}
