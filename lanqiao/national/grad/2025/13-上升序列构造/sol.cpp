// 蓝桥杯 2025 国赛 研究生组 · M · 上升序列构造
// 题意：只能在十进制表示中插入 0，使序列严格上升，求最少插入 0 的个数。
// 做法：从左到右维护上一个最终串 prev。对当前原串 s，先定目标位数 L：
//       L=max(|s|,|prev|)；若与 prev 等长但 s<=prev，则 L+1。
//       补零数 = L-|s|，把零集中放在首位之后构造新串，保证新串 > prev。
// 复杂度：O(n·L)，避免逐次 insert。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    string prev;
    long long ans = 0;

    for (int i = 0; i < n; ++i) {
        string s;
        cin >> s;
        int L = max((int)s.size(), (int)prev.size());
        if (L == (int)prev.size() && s <= prev) ++L;
        int zeros = L - (int)s.size();
        string cur = s[0] + string(zeros, '0') + s.substr(1);
        ans += zeros;
        prev = cur;
    }
    cout << ans << "\n";
    return 0;
}
