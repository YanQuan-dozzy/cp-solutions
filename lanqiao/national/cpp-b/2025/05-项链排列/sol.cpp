// 蓝桥杯 2025 国赛 C/C++ B 组 · E · 项链排列
// 题意：A 个 L、B 个 Q，构造相邻不同字符恰好 C 次的字典序最小字符串；无解输出 -1。
// 做法：L<Q，逐位贪心，优先放 L；用剩余珠子在“接上当前末位”前提下能达到的
//       最小/最大变化数判断后缀是否仍可完成。可行性区间内即放该字符。
// 复杂度：O(A+B)。
#include <bits/stdc++.h>
using namespace std;

// last: -1 无前一位，0 表示末位 L，1 表示末位 Q
long long maxSuffix(long long a, long long b, int last) {
    if (a == 0 && b == 0) return 0;
    if (a == 0 || b == 0) {
        int sole = (b == 0) ? 0 : 1;
        return (last != -1 && last != sole) ? 1 : 0;
    }
    long long internal = 2 * min(a, b) - (a == b ? 1 : 0);
    long long bonus = (last != -1) ? 1 : 0;
    return internal + bonus;
}

long long minSuffix(long long a, long long b, int last) {
    if (a == 0 && b == 0) return 0;
    if (a == 0 || b == 0) {
        int sole = (b == 0) ? 0 : 1;
        return (last != -1 && last != sole) ? 1 : 0;
    }
    return 1;  // 两种珠子都在，后缀内部至少一次变化
}

bool feasible(long long a, long long b, int last, long long t) {
    return minSuffix(a, b, last) <= t && t <= maxSuffix(a, b, last);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long A, B, C;
    cin >> A >> B >> C;

    if (C == 0) {
        if (A != 0 && B != 0) { cout << -1 << "\n"; return 0; }
        cout << string(A, 'L') << string(B, 'Q') << "\n";
        return 0;
    }
    if (A == 0 || B == 0) { cout << -1 << "\n"; return 0; }

    long long maxc = 2 * min(A, B) - (A == B ? 1 : 0);
    if (C > maxc) { cout << -1 << "\n"; return 0; }

    string ans;
    long long a = A, b = B, rem = C;
    int last = -1;
    while (a || b) {
        int placed = -1;
        for (int ch = 0; ch <= 1; ++ch) {  // 先尝试 L(0)，再 Q(1)
            if (ch == 0 && a == 0) continue;
            if (ch == 1 && b == 0) continue;
            long long na = a - (ch == 0);
            long long nb = b - (ch == 1);
            long long nrem = rem - (last != -1 && last != ch);
            if (feasible(na, nb, ch, nrem)) {
                placed = ch; a = na; b = nb; rem = nrem; break;
            }
        }
        if (placed == -1) { cout << -1 << "\n"; return 0; }
        ans.push_back(placed == 0 ? 'L' : 'Q');
        last = placed;
    }
    cout << ans << "\n";
    return 0;
}
