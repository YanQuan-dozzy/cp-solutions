// 蓝桥杯 2020 国赛 C/C++ C 组 · F · 重复字符串
// 做法：若 |S| 不能被 K 整除则无法变成 K 次重复字符串，输出 -1；否则按长度 L=|S|/K 分块，
//       同一列位置在 K 个块中取出现次数最多的字符，修改其余 K-max 个。
// 复杂度：O(|S|)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    int K;
    string S;
    cin >> K >> S;
    int n = (int)S.size();
    if (n % K != 0) { cout << -1 << "\n"; return 0; }

    int L = n / K, ans = 0;
    for (int j = 0; j < L; ++j) {
        int cnt[26] = {0}, mx = 0;
        for (int b = 0; b < K; ++b) {
            int c = S[b * L + j] - 'a';
            ++cnt[c];
            mx = max(mx, cnt[c]);
        }
        ans += K - mx;
    }
    cout << ans << "\n";
    return 0;
}
