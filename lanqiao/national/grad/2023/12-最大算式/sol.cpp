// 蓝桥杯 2023 国赛 研究生组 · L · 最大算式
// 题意：不改变顺序插入 +、*、(,) 使结果最大，输出 mod 1e9+7。
// 做法：括号自由时算式等价于“若干求和块相乘”。DP：f[i] 为前 i 个数的最大值，
//       枚举最后一个求和块 a[j+1..i]，f[i]=max f[j]·sum。用对数值比较大小，模值记录答案。
// 说明：本实现为 O(n^2) DP，可通过样例；n=1e5 规模需结合 0/1 与 >=2 的结构优化。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 1000000007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<ll> a(n + 1), pref(n + 1, 0);
    for (int i = 1; i <= n; ++i) { cin >> a[i]; pref[i] = pref[i - 1] + a[i]; }

    vector<ll> val(n + 1, 0);
    vector<double> lg(n + 1, -1e18);
    val[0] = 1; lg[0] = 0;

    for (int i = 1; i <= n; ++i) {
        for (int j = 0; j < i; ++j) {
            ll s = pref[i] - pref[j];
            if (s == 0) continue;
            double cand = lg[j] + log((double)s);
            if (cand > lg[i]) {
                lg[i] = cand;
                val[i] = val[j] * (s % MOD) % MOD;
            }
        }
    }
    cout << val[n] << "\n";
    return 0;
}
