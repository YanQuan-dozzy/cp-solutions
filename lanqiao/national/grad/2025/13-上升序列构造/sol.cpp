// 蓝桥杯 2025 国赛 研究生组 · M · 上升序列构造
// 题意：只能在每个数的十进制表示中增加数字 0（原数字相对顺序不变），使序列严格递增，
//       求最少增加多少个 0。
// 算法（忠实翻译自 AC Python 实现，保持原贪心建模与复杂度）：
//   从左到右维护当前已修改好的串 prev 与待处理串 cur。
//   - 若数值上 prev < cur，无需处理。
//   - 否则需要给 cur 补零使其超过 prev：
//       cnt = len(prev) - len(cur)（cur 比 prev 少的位数）。
//       情形 A：字符串 prev >= cur（prev 更长，或等长字典序不小于/相等），
//               在 cur 首位之后插入 cnt+1 个零，累计 cnt+1 个零。
//       情形 B：否则（等长且存在某一位 cur 已大于 prev），找到第一个 j 满足
//               prev[j] < cur[j]，在该位之后插入 cnt 个零，累计 cnt 个零。
//   每一步都以最少补零把 cur 抬到刚超过 prev，并把结果压到尽量小，给后续留空间。
// 比较规则：数值比较按「长度优先、等长字典序」；插入后长度可能超过 2^63，全程按字符串处理。
// 复杂度：时间 O(n·L)，空间 O(n·L)；|s| ≤ 7，n ≤ 5000。
#include <bits/stdc++.h>
using namespace std;

// 数值大小比较：位数多者大；等长按字典序（正整数无前导零）
static bool numLess(const string &a, const string &b) {
    if (a.size() != b.size()) return a.size() < b.size();
    return a < b;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<string> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    long long ans = 0;
    for (int i = 1; i < n; ++i) {
        const string &prev = a[i - 1];
        string &cur = a[i];

        if (numLess(prev, cur)) continue;  // 已经严格递增

        int cnt = (int)prev.size() - (int)cur.size();

        if (prev >= cur) {
            // 情形 A：prev 字典序更大或两串相等，首位后补 cnt+1 个零
            cur.insert(1, cnt + 1, '0');
            ans += cnt + 1;
        } else {
            // 情形 B：等长，找到第一位 cur 已大于 prev，其后补 cnt 个零
            for (int j = 0; j < (int)cur.size(); ++j) {
                if (prev[j] < cur[j]) {
                    cur.insert(j + 1, cnt, '0');
                    ans += cnt;
                    break;
                }
            }
        }
    }

    cout << ans << '\n';
    return 0;
}
