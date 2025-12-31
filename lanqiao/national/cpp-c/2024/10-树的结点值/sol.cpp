// 蓝桥杯 2024 国赛 C/C++ C 组 · J · 树的结点值
// 洛谷 P12317  https://www.luogu.com.cn/problem/P12317
// 题意：结点 i 的值 = 其子树内与 i 奇偶性相同的结点个数。
// 做法：父结点编号小于子结点，故按编号从大到小处理，把每个结点的两类奇偶计数累加到父结点。
// 复杂度 O(n)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> par(n + 1, 0);
    for (int i = 2; i <= n; ++i) cin >> par[i];

    vector<array<long long, 2>> cnt(n + 1, {0, 0});
    for (int i = 1; i <= n; ++i) cnt[i][i & 1] = 1;

    for (int i = n; i >= 2; --i) {
        cnt[par[i]][0] += cnt[i][0];
        cnt[par[i]][1] += cnt[i][1];
    }

    for (int i = 1; i <= n; ++i) {
        cout << cnt[i][i & 1] << "\n";
    }
    return 0;
}
