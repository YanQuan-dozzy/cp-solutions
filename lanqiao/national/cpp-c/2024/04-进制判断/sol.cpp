// 进制判断（20130）
// 给定字符串表示的数与上限 b，判断它能在 2/4/8/16 进制中哪些进制下合法且数值不超过 b。
// 恰好只有一种进制成立时输出该进制下的数值，否则输出 -1。
// 复杂度：O(T * 4 * L)
#include <bits/stdc++.h>
using namespace std;

// 按 base 解析；有非法数字或超过 limit 返回 -1
static long long parseIn(const string &s, int base, long long limit) {
    long long value = 0;
    for (char c : s) {
        int digit;
        if (c >= '0' && c <= '9') digit = c - '0';
        else if (c >= 'A' && c <= 'Z') digit = c - 'A' + 10;
        else return -1;
        if (digit >= base) return -1;
        value = value * base + digit;
        if (value > limit) return -1;
    }
    return value;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        string s;
        long long limit;
        cin >> s >> limit;

        static const int BASES[4] = {2, 4, 8, 16};
        long long value = -1;
        int hits = 0;
        for (int base : BASES) {
            long long v = parseIn(s, base, limit);
            if (v != -1) { ++hits; value = v; }
        }

        cout << (hits == 1 ? value : -1);
        if (T) cout << '\n';
    }
    cout << '\n';
    return 0;
}
