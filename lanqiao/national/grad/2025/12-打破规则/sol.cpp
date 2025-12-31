// 蓝桥杯 2025 国赛 研究生组 · L · 打破规则
// 题意：规则=三针互异且第二长是 A 或 C；每次可把某针长度 -1（保持正整数），求打破规则的最少次数。
// 做法：若初始已打破规则（有相等 或 第二长是 B），答案 0；
//       否则打破规则最省的方式是把某两根调到相等，代价即两根长度之差，取三者最小。
// 复杂度：O(1)。已对 1..8 全枚举暴力核对一致。
#include <bits/stdc++.h>
using namespace std;

// 判断当前长度是否已打破规则
bool breaks(int a, int b, int c) {
    if (a == b || a == c || b == c) return true;
    vector<pair<int, int>> v = {{a, 0}, {b, 1}, {c, 2}};
    sort(v.begin(), v.end());
    return v[1].second == 1;  // 中位数（第二长）是 B
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int A, B, C;
    cin >> A >> B >> C;
    if (breaks(A, B, C)) {
        cout << 0 << "\n";
        return 0;
    }
    cout << min({abs(A - B), abs(A - C), abs(B - C)}) << "\n";
    return 0;
}
