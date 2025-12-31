// 蓝桥杯 2021 省赛 C/C++ A 组 · I · 括号序列
// 题意：向原括号序列中插入最少数量的括号使其合法，问能得到多少种本质不同的结果（模 1e9+7）。
// 做法：最少插入时，插入的左括号、右括号各占一段，互不影响，因此答案是
//       (只插入左括号的最少方案数) × (只插入右括号的最少方案数)，后者把序列反转并交换左右括号后同样计算。
//       以每个右括号为隔板做 DP：add[i] 表示第 i 个右括号左边至少要有几个左括号，
//       dp[i][j] 表示第 i 个右括号之前插入了 j 个左括号的方案数，dp[i][j] = sum_{k=add[i-1]..j} dp[i-1][k]，
//       前缀和优化后单次 O(n^2)，滚动数组 O(n) 空间。
// 复杂度：O(|s|^2)，|s| <= 5000。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MOD = 1000000007;

// 只插入左括号，返回最少插入下的方案数
ll work(const string &s) {
    vector<int> add;                 // add[i]：第 i 个右括号前至少需要的左括号数
    int lcnt = 0, rcnt = 0;
    for (char c : s) {
        if (c == '(') {
            ++lcnt;
        } else {
            ++rcnt;
            if (lcnt) { --lcnt; --rcnt; }   // 能和原有左括号配对，就不必额外插入
            add.push_back(rcnt);
        }
    }
    int num = (int)add.size();
    if (num == 0) return 1;          // 没有右括号，无需插入左括号，方案唯一
    vector<ll> prev(num + 2, 0), cur(num + 2, 0), pre(num + 2, 0);
    for (int j = add[0]; j <= num; ++j) prev[j] = 1;   // 第一个右括号前可插 add[0]..num 个左括号
    for (int i = 1; i < num; ++i) {
        pre[0] = prev[0];
        for (int j = 1; j <= num; ++j) pre[j] = (pre[j - 1] + prev[j]) % MOD;
        fill(cur.begin(), cur.end(), 0);
        int lo = add[i - 1];
        ll sub = (lo >= 1) ? pre[lo - 1] : 0;
        for (int j = add[i]; j <= num; ++j) cur[j] = (pre[j] - sub + MOD) % MOD;
        prev.swap(cur);
    }
    return prev[add[num - 1]];
}

int main() {
    string s;
    if (!(cin >> s)) return 0;
    ll left = work(s);
    string t = s;
    reverse(t.begin(), t.end());
    for (char &c : t) c = (c == '(' ? ')' : '(');
    ll right = work(t);
    ll ans = left * right % MOD;
    cout << ans << '\n';
    return 0;
}
