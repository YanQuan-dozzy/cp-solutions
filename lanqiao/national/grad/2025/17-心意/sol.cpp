// 蓝桥杯 2025 国赛 研究生组 · Q · 心意
// 题意：旋转序列 a（参数 k）后，存在常数 x 使 a'_i + x = b_i 对所有 i 成立；求最小 k，不存在 -1。
// 做法：对齐要求相邻差相等，即 b 的相邻差序列应在 a 翻倍序列的相邻差序列中出现（KMP）。
//       命中起点 k 后，再校验 b_i - a_{(k+i) mod n} 为同一常数。
// 复杂度：O(n)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> a(n), b(n);
    for (auto& x : a) cin >> x;
    for (auto& x : b) cin >> x;

    if (n == 1) { cout << 0 << "\n"; return 0; }

    vector<long long> a2;
    for (int i = 0; i < 2 * n; ++i) a2.push_back(a[i % n]);

    // 相邻差序列
    vector<long long> text(2 * n - 1), pat(n - 1);
    for (int j = 1; j < 2 * n; ++j) text[j - 1] = a2[j] - a2[j - 1];
    for (int i = 1; i < n; ++i) pat[i - 1] = b[i] - b[i - 1];

    // KMP 失配函数
    vector<int> fail(n - 1, 0);
    for (int i = 1, j = 0; i < n - 1; ++i) {
        while (j > 0 && pat[i] != pat[j]) j = fail[j - 1];
        if (pat[i] == pat[j]) ++j;
        fail[i] = j;
    }

    int ans = -1;
    for (int i = 0, j = 0; i < (int)text.size(); ++i) {
        while (j > 0 && text[i] != pat[j]) j = fail[j - 1];
        if (text[i] == pat[j]) ++j;
        if (j == n - 1) {
            int k = i - (n - 1) + 1;  // 旋转起点
            if (k < n) {
                long long x = b[0] - a2[k];
                bool ok = true;
                for (int t = 1; t < n; ++t) {
                    if (b[t] - a2[k + t] != x) { ok = false; break; }
                }
                if (ok) { ans = k; break; }
            }
            j = fail[j - 1];
        }
    }
    cout << ans << "\n";
    return 0;
}
