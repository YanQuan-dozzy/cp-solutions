// 混乘数字（17121）
// 统计满足下面条件的整数 n 的个数：n = a * b（a, b 为正整数），且 n 的十进制数字
// 多重集恰好等于 a 与 b 拼起来的数字多重集（顺序不限、不许多也不许少）。
// 枚举 a、b（乘积超过 1e6 立即截断），用计数桶比较数字分布，最后用标记数组去重。
// 复杂度：约 O(LIM * ln LIM) ≈ 1.4e7 次桶比较
#include <bits/stdc++.h>
using namespace std;

// n 的数字分布是否正好等于 a 与 b 的数字分布合并
static bool sameDigits(long long n, long long a, long long b) {
    int cnt[10] = {0};
    for (; n > 0; n /= 10) ++cnt[n % 10];
    for (; a > 0; a /= 10) --cnt[a % 10];
    for (; b > 0; b /= 10) --cnt[b % 10];
    for (int d = 0; d < 10; ++d)
        if (cnt[d] != 0) return false;
    return true;
}

int main() {
    const int LIM = 1000000;
    vector<char> used(LIM + 1, 0);
    int ans = 0;

    for (int a = 1; a <= LIM; ++a) {
        for (int b = 1; a * 1LL * b <= LIM; ++b) {
            long long n = 1LL * a * b;
            if (used[n]) continue;
            if (sameDigits(n, a, b)) {
                used[n] = 1;
                ++ans;
            }
        }
    }

    cout << ans << '\n';
    return 0;
}
