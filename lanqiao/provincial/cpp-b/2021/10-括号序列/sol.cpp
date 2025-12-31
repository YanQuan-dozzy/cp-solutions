// 蓝桥杯 2021 省赛 B 组 J · 括号序列
//
// 题意：给定括号串 s，最少添加若干括号使其合法，求本质不同（即最终字符串不同）的添加结果数，模 1e9+7。
// 做法：最少添加的左括号数 L 与右括号数 R 是确定的；且因为添加数最少，添加的左括号与右括号互不影响
//   （不存在同一空隙里先加一个无用配对的情形），故答案 = 只补左括号的方案数 × 只补右括号的方案数。
//   只补左括号：以每个右括号为分界，贪心求出它前面至少要有多少左括号 add[i]；
//   把 L 个左括号分配到 num 个空隙（第 i 个右括号之前、第 i-1 个右括号之后），
//   dp[i][j] = 前 i 个右括号前共加了 j 个左括号的方案数，转移是前缀和，滚动数组做到 O(num^2)。
//   补右括号即把串「反转并左右互换」后同样计算。
// 复杂度：O(n^2)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1000000007;

ll work(const string& s) {
    int n = (int)s.size();
    vector<int> add(n + 1, 0);
    int lcnt = 0, rcnt = 0, num = 0;      // lcnt: 可用左括号数；rcnt: 未被匹配的右括号数
    for (char c : s) {
        if (c == '(') {
            ++lcnt;
        } else {
            ++rcnt;
            ++num;
            if (lcnt) { --lcnt; --rcnt; }
            add[num] = rcnt;              // 第 num 个右括号前至少要补这么多左括号
        }
    }
    if (num == 0) return 1;               // 没有右括号：不需要补左括号，唯一方案

    vector<ll> prev(num + 1, 0), cur(num + 1, 0);
    for (int j = add[1]; j <= num; ++j) prev[j] = 1;   // 第一个右括号前放 j 个左括号
    for (int i = 2; i <= num; ++i) {
        fill(cur.begin(), cur.end(), 0);
        ll sum = 0;
        for (int j = 0; j <= add[i]; ++j) sum = (sum + prev[j]) % MOD;
        cur[add[i]] = sum;                // dp[i][j] = Σ_{k<=j} dp[i-1][k]
        for (int j = add[i] + 1; j <= num; ++j)
            cur[j] = (cur[j - 1] + prev[j]) % MOD;
        prev.swap(cur);
    }
    return prev[add[num]];
}

int main() {
    string s;
    if (!(cin >> s)) return 0;
    string t(s.rbegin(), s.rend());
    for (char& c : t) c = (c == '(' ? ')' : '(');     // 反转并左右互换
    ll ans = work(s) * work(t) % MOD;
    printf("%lld\n", ans);
    return 0;
}
