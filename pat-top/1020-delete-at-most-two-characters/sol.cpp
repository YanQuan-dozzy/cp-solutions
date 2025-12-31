#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// E[i][d] = 用 s 的前 i 个字符删掉恰好 d 个字符能得到的不同字符串个数
// （不同长度自然不会重复，所以按 (i,d) 分层计数即可）
// 经典「不同子序列」递推，把长度维换成删除数维：
//   E[i][d] = E[i-1][d] + E[i-1][d-1] - E[p-1][p-i+d]
// 其中 p 是 s[i-1] 上一次出现的位置；因为 d ≤ 2，只有距离 ≤ 2 的上次出现才有修正项。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    if (!(cin >> s)) return 0;
    int n = (int)s.size();

    vector<ll> E0(n + 1, 0), E1(n + 1, 0), E2(n + 1, 0);
    E0[0] = 1;
    vector<int> last(26, 0);          // 1-based 位置，0 表示没出现过

    for (int i = 1; i <= n; ++i) {
        int c = s[i - 1] - 'a';
        E0[i] = 1;                                    // 一个都不删
        // d = 1
        ll v1 = E1[i - 1] + E0[i - 1];
        if (last[c] && last[c] == i - 1) v1 -= 1;     // 修正项 k = p-i+1 = 0，E0[p-1] = 1
        E1[i] = v1;
        // d = 2
        if (i >= 2) {
            ll v2 = E2[i - 1] + E1[i - 1];
            if (last[c]) {
                int p = last[c], k = p - i + 2;
                if (k == 0) v2 -= E0[p - 1];
                else if (k == 1) v2 -= E1[p - 1];
                else if (k == 2) v2 -= E2[p - 1];
            }
            E2[i] = v2;
        }
        last[c] = i;
    }

    printf("%lld\n", 1 + E1[n] + E2[n]);
    return 0;
}
