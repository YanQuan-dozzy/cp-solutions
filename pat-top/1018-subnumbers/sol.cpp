#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 1000000007LL;

// 每个数字 s[i] 对答案的贡献：
//   合法子串起点 k 必须 s[k] != '0' 且 k <= i（这样的 k 有 cnt 个）
//   终点 j >= i，权重 10^(j-i)，总和 G[i] = 1 + 10 + ... + 10^(n-1-i)
int main() {
    string s;
    if (!(cin >> s)) return 0;
    int n = (int)s.size();

    vector<ll> G(n, 0);
    G[n - 1] = 1;
    for (int i = n - 2; i >= 0; --i) G[i] = (1 + 10 * G[i + 1]) % MOD;

    ll ans = 0, cnt = 0;
    for (int i = 0; i < n; ++i) {
        if (s[i] != '0') ++cnt;                 // 可以作为起点的前缀个数
        ans = (ans + (s[i] - '0') * cnt % MOD * G[i]) % MOD;
    }
    printf("%lld\n", ans % MOD);
    return 0;
}
