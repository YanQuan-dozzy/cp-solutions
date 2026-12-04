// 蓝桥 21843 压缩字符串（2026 国赛 Python A 组 J）
// 保留 k 个字符（含全部 '#'，其余由删除操作保证），把非 '#' 段各自视为一组：
// 段内先求「长度 l 的不同子序列个数」T[l]（f0/f1 分别记以 0/1 结尾的方案数），
// 再做分组背包：dp[用掉的可删字符数]，答案是 dp[k - '#']。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 998244353;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    if (!(cin >> n >> k)) return 0;
    string s;
    cin >> s;
    int hashCnt = 0;
    for (char c : s) if (c == '#') ++hashCnt;
    if (k < hashCnt || k > n) { cout << 0 << "\n"; return 0; }
    int need = k - hashCnt;

    vector<ll> dp(need + 1, 0);
    dp[0] = 1;
    int i = 0;
    while (i < n) {
        if (s[i] == '#') { ++i; continue; }
        int j = i;
        while (j < n && s[j] != '#') ++j;
        int segLen = j - i;
        int maxL = min(segLen, need);

        vector<ll> f0(maxL + 1, 0), f1(maxL + 1, 0), T(maxL + 1, 0);
        T[0] = 1;
        for (int p = i; p < j; ++p) {
            vector<ll> oldT = T;
            if (s[p] == '0') {
                for (int l = maxL; l >= 1; --l) f0[l] = oldT[l - 1];
            } else {
                for (int l = maxL; l >= 1; --l) f1[l] = oldT[l - 1];
            }
            for (int l = 1; l <= maxL; ++l) T[l] = (f0[l] + f1[l]) % MOD;
        }

        vector<ll> ndp(need + 1, 0);
        for (int tot = 0; tot <= need; ++tot) {
            if (!dp[tot]) continue;
            for (int l = 1; l <= maxL && tot + l <= need; ++l)
                ndp[tot + l] = (ndp[tot + l] + dp[tot] * T[l]) % MOD;
        }
        dp.swap(ndp);
        i = j;
    }
    cout << dp[need] % MOD << "\n";
    return 0;
}
