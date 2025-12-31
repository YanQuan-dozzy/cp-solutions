// 蓝桥杯 2025 国赛 C/C++ C 组 · D · 打破规则
// 洛谷 P12879  https://www.luogu.com.cn/problem/P12879
// 题意：原规则 = 三数互不相同 且 第二长的是 A 或 C。每次可将任一指针长度减 1（保持正整数），
//       求打破规则（出现相等，或第二长变成 B）所需最少操作次数。
// 做法：先判断是否已打破；否则枚举三条相等化代价，以及把 B 降到 A、C 之间上界的代价，取最小。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long A, B, C;
    cin >> A >> B >> C;

    bool distinct = (A != B) && (A != C) && (B != C);
    long long med = A + B + C - min({A, B, C}) - max({A, B, C});
    bool ruleHolds = distinct && (med == A || med == C);

    if (!ruleHolds) {
        cout << 0 << "\n";
        return 0;
    }

    long long ans = min({llabs(A - B), llabs(A - C), llabs(B - C)});

    long long lo = min(A, C), hi = max(A, C);
    if (B > hi) ans = min(ans, B - hi);  // 把 B 降到上界，使其成为中位
    // B < lo 时只能继续下调，无法上调成中位，故不考虑

    cout << ans << "\n";
    return 0;
}
