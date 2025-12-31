#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 1000000007LL;

// 第 i 步恰好拿走 i 颗，所以取 k 步后总数必然是 k(k+1)/2。
// 因此 N 必须能写成 k(k+1)/2；然后把 {1..k} 分给红/蓝两串，
// 红串总量 s 必须满足 N-B <= s <= A，求这样的子集个数。
int main() {
    int N, A, B;
    if (scanf("%d %d %d", &N, &A, &B) != 3) return 0;

    int k = 0;
    ll total = 0;
    while (total < N) { ++k; total += k; }
    if (total != N) { printf("0\n"); return 0; }

    // dp[s] = 用 1..i 凑出和 s 的方案数
    vector<ll> dp(N + 1, 0);
    dp[0] = 1;
    int reach = 0;
    for (int i = 1; i <= k; ++i) {
        for (int s = reach; s >= 0; --s) {
            if (!dp[s]) continue;
            dp[s + i] = (dp[s + i] + dp[s]) % MOD;
        }
        reach += i;
    }

    int lo = max(0, N - B), hi = min(A, N);
    ll ans = 0;
    for (int s = lo; s <= hi; ++s) ans = (ans + dp[s]) % MOD;
    printf("%lld\n", ans);
    return 0;
}
