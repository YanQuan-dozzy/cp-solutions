#include <bits/stdc++.h>
using namespace std;

// 互质：1018 = 2 * 509，509 是质数
// 1..2020 中与 1018 互质 = 2020 - 偶数(1010) - 509 的倍数(3) + 1018 的倍数(1) = 1008
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n = 2020, cnt = 0;
    for (int i = 1; i <= n; ++i)
        if (__gcd(i, 1018) == 1) ++cnt;
    cout << cnt << '\n';
    return 0;
}
