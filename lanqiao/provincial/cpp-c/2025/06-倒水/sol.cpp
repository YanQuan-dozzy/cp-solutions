// 蓝桥杯 2025 省赛 C/C++ C 组 · F · 倒水
//
// 题意：第 i 个瓶子与第 i+k 个同色，可把水从较前的瓶子倒进同色的较后瓶子（整数单位）。
//       任意次操作后，所有瓶子中水量的最小值最大是多少。
// 做法：颜色只在同余类 mod k 内互通；且水只能往「后面」流，所以对同余类按位置取前缀和，
//       该组能保证的最小值不超过 min_j(前缀和 / j)（前 j 个瓶子只能把它们自己的水均分）。
//       这个上界可以取到（把前缀多余的水都往后推）。答案 = 所有同余类该值的最小值。
//       若 k >= n，每个瓶子自成一组，答案就是 min(a_i)。
// 复杂度：O(n)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int n, k;
    if (scanf("%d %d", &n, &k) != 2) return 0;
    vector<ll> a(n + 1);
    for (int i = 1; i <= n; ++i) scanf("%lld", &a[i]);

    ll ans = LLONG_MAX;
    if (k >= n) {
        for (int i = 1; i <= n; ++i) ans = min(ans, a[i]);
    } else {
        for (int r = 1; r <= k; ++r) {
            ll sum = 0;
            int cnt = 0;
            for (int i = r; i <= n; i += k) {
                sum += a[i];
                ++cnt;
                ans = min(ans, sum / cnt);
            }
        }
    }
    printf("%lld\n", ans);
    return 0;
}
