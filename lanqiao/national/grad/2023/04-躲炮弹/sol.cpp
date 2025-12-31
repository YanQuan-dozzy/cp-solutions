// 蓝桥杯 2023 国赛 研究生组 · D · 躲炮弹
// 题意：人物初始距炮塔 n，炮弹会落在区间 [L,R] 中某个整数 x 的所有倍数位置；
//       人物只能在发射前移动，每步距离 ±1，求保证一定躲过的最少步数。
// 做法：安全位置 y 不能被 [L,R] 中任何整数整除。
//       y < L 时必然安全；y ∈ [L,R] 必然不安全；y > R 时枚举其因数判断是否落在 [L,R]。
//       从 n 向两侧就近搜索第一个安全位置，步数即答案。
// 复杂度：就近搜索，候选数很少；每个候选 O(sqrt(y)) 判因数。
#include <bits/stdc++.h>
using namespace std;

// 判断 y 是否不会被 [L,R] 中任何整数整除
bool safe(long long y, long long L, long long R) {
    if (y < L) return true;          // 小于 L 的正整数不可能有 ≥L 的因数
    if (y <= R) return false;        // 本身就在 [L,R]，被自己击中
    for (long long d = 2; d * d <= y; ++d) {
        if (y % d == 0) {
            if (d >= L && d <= R) return false;
            if (y / d >= L && y / d <= R) return false;
        }
    }
    if (y >= L && y <= R) return false;
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, L, R;
    cin >> n >> L >> R;

    long long ans = LLONG_MAX;
    if (n >= 1 && safe(n, L, R)) ans = 0;

    for (long long d = 1; ans == LLONG_MAX; ++d) {
        long long up = n + d;
        if (safe(up, L, R)) { ans = d; break; }
        long long down = n - d;
        if (down >= 1 && safe(down, L, R)) { ans = d; break; }
    }
    cout << ans << "\n";
    return 0;
}
