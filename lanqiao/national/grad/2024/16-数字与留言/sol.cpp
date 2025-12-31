// 蓝桥杯 2024 国赛 研究生组 · P · 数字与留言
// 统计 1~x 中不含数位 2、4 的正整数，按模 2024 的余数分桶；再统计和模 2024 为 y 的
// 无序三元组（三数互不相同）。数位 DP 求余数计数，三元组按“三互异 / 两同一异 / 三同”分类。
// 复杂度 O(L·2024·8 + 2024²)。
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;
const int R = 2024;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long x;
    int y;
    cin >> x >> y;
    string s = to_string(x);
    int L = (int)s.size();

    vector<int> D = {0, 1, 3, 5, 6, 7, 8, 9};

    // f[l][r]：长度 l 的自由数字序列（含前导零）余数为 r 的个数
    vector<vector<long long>> f(L + 1, vector<long long>(R, 0));
    f[0][0] = 1;
    vector<long long> p10(L + 1, 1);
    for (int i = 1; i <= L; ++i) p10[i] = p10[i - 1] * 10 % R;

    for (int l = 1; l <= L; ++l) {
        for (int r = 0; r < R; ++r) {
            if (f[l - 1][r] == 0) continue;
            for (int d : D) {
                int nr = (r * 10 + d) % R;
                f[l][nr] = (f[l][nr] + f[l - 1][r]) % MOD;
            }
        }
    }

    vector<long long> cnt(R, 0);

    // 位数小于 L 的合法数
    for (int len = 1; len < L; ++len) {
        for (int d : D) {
            if (d == 0) continue;
            int rest = len - 1;
            for (int r = 0; r < R; ++r) {
                if (f[rest][r] == 0) continue;
                int nr = (d * p10[rest] + r) % R;
                cnt[nr] = (cnt[nr] + f[rest][r]) % MOD;
            }
        }
    }

    // 位数等于 L，tight 枚举
    int pre = 0;
    bool tightOk = true;
    for (int i = 0; i < L && tightOk; ++i) {
        int limit = s[i] - '0';
        for (int d : D) {
            if (i == 0 && d == 0) continue;
            if (d >= limit) break;
            int rest = L - 1 - i;
            int prefix = (pre * 10 + d) % R;
            for (int r = 0; r < R; ++r) {
                if (f[rest][r] == 0) continue;
                int nr = (prefix * p10[rest] + r) % R;
                cnt[nr] = (cnt[nr] + f[rest][r]) % MOD;
            }
        }
        // 继续 tight：当前位必须本身合法
        bool curValid = false;
        for (int d : D) if (d == limit) curValid = true;
        if (!curValid) { tightOk = false; break; }
        pre = (pre * 10 + limit) % R;
    }
    if (tightOk) cnt[pre] = (cnt[pre] + 1) % MOD;  // x 本身

    // 三元组计数
    long long inv2 = (MOD + 1) / 2;
    long long inv6 = 166666668;
    auto C2 = [&](long long c) { return c * (c - 1) % MOD * inv2 % MOD; };
    auto C3 = [&](long long c) { return c * (c - 1) % MOD * (c - 2) % MOD * inv6 % MOD; };

    long long ans = 0;

    // 三同余
    for (int r = 0; r < R; ++r) {
        if ((3 * r) % R == y) ans = (ans + C3(cnt[r])) % MOD;
    }
    // 两同一异
    for (int r = 0; r < R; ++r) {
        int s2 = ((y - 2 * r) % R + R) % R;
        if (s2 == r) continue;
        ans = (ans + C2(cnt[r]) * cnt[s2]) % MOD;
    }
    // 三互异：r < s < t
    for (int r = 0; r < R; ++r) {
        for (int s2 = r + 1; s2 < R; ++s2) {
            int t = ((y - r - s2) % R + R) % R;
            if (t > s2) {
                ans = (ans + cnt[r] * cnt[s2] % MOD * cnt[t]) % MOD;
            }
        }
    }

    cout << ans << "\n";
    return 0;
}
