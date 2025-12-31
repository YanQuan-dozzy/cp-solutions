#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    string s;
    if (!getline(cin, s)) return 0;
    int n = (int)s.size();
    // f[i][j]: 从 s[0..i-1] 删恰好 j 个字符得到的不同串数
    vector<array<ll,4>> f(n + 1);
    for (int j = 0; j < 4; ++j) f[0][j] = 0;
    f[0][0] = 1;

    int last[26];
    for (int c = 0; c < 26; ++c) last[c] = -1;

    for (int i = 1; i <= n; ++i) {
        int c = s[i - 1] - 'a';
        for (int j = 0; j < 4; ++j) {
            if (j > i) { f[i][j] = 0; continue; }
            ll val = 0;
            if (j >= 1) val += f[i - 1][j - 1];
            val += f[i - 1][j];
            int q = last[c];
            if (q >= 0) {
                int k = q - i + j + 1;
                if (k >= 0 && k <= 3) {
                    val -= f[q][k];
                }
            }
            f[i][j] = val;
        }
        last[c] = i - 1;
    }

    ll ans = 0;
    for (int j = 0; j < 4 && j <= n; ++j) ans += f[n][j];
    printf("%lld\n", ans);
    return 0;
}
