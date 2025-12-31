// 蓝桥杯 2025 国赛 研究生组 · D · 数字配对
// 题意：数组中最多取多少个互不相交的数对 (i,j)，i<j 且 a_j-a_i=1，每个数至多一次。
// 做法：把数值看成一条链，相邻数值之间连边，问题即链上最大匹配。
//       从左到右扫描，当前数 x 若能与之前尚未配对的 x-1 配对就配对，否则把 x 留作未配对。
// 复杂度：O(n)，计数数组大小 1e6。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    const int MAXV = 1000001;
    vector<int> unmatched(MAXV, 0);
    int ans = 0;
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        if (x > 1 && unmatched[x - 1] > 0) {
            --unmatched[x - 1];
            ++ans;
        } else {
            ++unmatched[x];
        }
    }
    cout << ans << "\n";
    return 0;
}
