// 蓝桥杯 2023 省赛 C/C++ C 组 · C · 三国游戏
//
// 题意：n 个事件，第 i 个事件让 X,Y,Z 分别增加 A_i,B_i,C_i。可以选择任意子集发生，
//       问最多能发生多少个事件，使得最终某一国的兵力大于另外两国之和；无解输出 -1。
// 做法：对每个国家单独考虑。以魏国为例，事件 i 对「X - Y - Z」的贡献是 d_i = A_i - B_i - C_i，
//       要选尽量多的事件且总和 > 0：按 d_i 从大到小贪心累加，一旦总和 <= 0 就停止，
//       此时的个数就是该国能赢的最多事件数（排序后取前缀和的最大长度，显然最优）。
//       三个国家取最大值，全为 0 则输出 -1。
// 复杂度：O(n log n)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<ll> A(n), B(n), C(n);
    for (ll& x : A) scanf("%lld", &x);
    for (ll& x : B) scanf("%lld", &x);
    for (ll& x : C) scanf("%lld", &x);

    ll best = 0;
    for (int who = 0; who < 3; ++who) {
        vector<ll> d(n);
        for (int i = 0; i < n; ++i) {
            ll x = (who == 0 ? A[i] : who == 1 ? B[i] : C[i]);
            ll y = (who == 0 ? B[i] : who == 1 ? A[i] : A[i]);
            ll z = (who == 0 ? C[i] : who == 1 ? C[i] : B[i]);
            d[i] = x - y - z;
        }
        sort(d.begin(), d.end(), greater<ll>());
        ll sum = 0, cnt = 0;
        for (ll v : d) {
            sum += v;
            if (sum <= 0) break;
            ++cnt;
        }
        best = max(best, cnt);
    }
    printf("%lld\n", best == 0 ? -1 : best);
    return 0;
}
