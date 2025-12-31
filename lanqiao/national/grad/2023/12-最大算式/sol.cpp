// 最大算式（17130）
// 把 n 个数按顺序拼成算式求最大值：乘积优先，遇到 1 就并入相邻因子（1*x = x+1 更划算），
// 遇到 0 直接跳过（乘上去只会变小）。规则如下，用栈维护当前因子：
//   当前是 1 且栈非空：
//     - 栈顶是 2 → 2+1 比 1*2 大，栈顶改成 3
//     - 栈顶大于后一个数 → 把 1 并到后一个数上（后一个数 +1）
//     - 否则栈顶 +1
//   其余情况直接入栈。
// 最后把栈里所有因子相乘，对 1e9+7 取模。
// 复杂度：O(n)
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;
const long long INF = 100000000LL;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<long long> a(n + 2, INF);      // 两侧加哨兵，省去边界判断
    for (int i = 1; i <= n; ++i) cin >> a[i];

    vector<long long> factor;
    factor.reserve(n);

    for (int i = 1; i <= n; ++i) {
        if (a[i] == 0) continue;          // 0 不参与
        if (a[i] == 1 && !factor.empty()) {
            long long top = factor.back();
            if (top == 2) {
                factor.back() = 3;        // 2 + 1 > 2 * 1
            } else if (top > a[i + 1]) {
                ++a[i + 1];               // 1 并给后一个数
            } else {
                factor.back() = top + 1;
            }
        } else {
            factor.push_back(a[i]);
        }
    }

    long long ans = 1;
    for (long long x : factor) ans = ans * x % MOD;
    cout << ans << '\n';
    return 0;
}
