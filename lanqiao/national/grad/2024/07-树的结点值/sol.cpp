// 蓝桥杯 2024 国赛 研究生组 · G · 树的结点值
// 每个结点的值 = 其子树内与该结点编号奇偶性相同的结点个数。
// 输入保证 F_i < i，故按编号从大到小累加子树统计即可，无需建表 DFS。
// 复杂度 O(n)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> fa(n + 1, 0);
    for (int i = 2; i <= n; ++i) cin >> fa[i];

    // s[u][0/1]：子树内偶/奇编号结点数量
    vector<array<long long, 2>> s(n + 1, {0, 0});

    for (int i = n; i >= 1; --i) {
        ++s[i][i & 1];  // 计入自身
        if (fa[i] != 0) {
            s[fa[i]][0] += s[i][0];
            s[fa[i]][1] += s[i][1];
        }
    }

    for (int i = 1; i <= n; ++i) {
        cout << s[i][i & 1] << "\n";
    }
    return 0;
}
