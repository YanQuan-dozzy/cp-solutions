// 蓝桥杯 2026 国赛 C/C++ B 组 · I · 货架换签
// 组别：C/C++ B 组
// 洛谷 P16801  https://www.luogu.com.cn/problem/P16801
// 题意：可任意多次交换两个等长、且 1 的个数相同的不重叠连续片段（片段内顺序不变），
//       求可达的字典序最小 0/1 串。
// 做法：交换等长等 1 数的两个片段时，片段内 1 的下标一增一减、数量相等，故相互抵消，
//       不变量只有两个：1 的总数 cnt、所有 1 的下标之和 sum。
//       （可达性以这两个不变量为准：满足相同 cnt 与 sum 的排列均可通过合法操作达到。）
//       从左到右贪心能放 0 就放 0：若当前放 0，余下 cnt 个 1 只能放在后续位置，
//       其下标和最小为最靠左的连续 cnt 个位置之和，最大为最靠右的连续 cnt 个位置之和
//       （等差数列）；目标 sum 落在区间内才放 0，否则必须放 1。
// 复杂度：O(n)。
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// 闭区间 [l, r] 的整数和（0 下标）。
ll arith(ll l, ll r) {
    if (l > r) return 0;
    return (l + r) * (r - l + 1) / 2;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    string s;
    cin >> n >> s;

    ll cnt = 0, sum = 0;
    for (int i = 0; i < n; ++i) {
        if (s[i] == '1') {
            ++cnt;
            sum += i;  // 0 下标
        }
    }

    string ans;
    for (int i = 0; i < n; ++i) {
        // 若在位置 i 放 0，余下 cnt 个 1 放在 [i+1, n-1] 中。
        ll minSum = arith(i + 1, i + cnt);       // 最靠左的 cnt 个位置
        ll maxSum = arith(n - cnt, n - 1);       // 最靠右的 cnt 个位置
        if (cnt == 0 || (sum >= minSum && sum <= maxSum)) {
            ans.push_back('0');
        } else {
            ans.push_back('1');
            --cnt;
            sum -= i;
        }
    }

    cout << ans << '\n';
    return 0;
}
