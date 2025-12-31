// 蓝桥杯 2024 国赛 C/C++ B 组 · J · 最长回文前后缀
// 题意：删除 S 中一个任意长度的连续子串，使新串的“最长回文前后缀”长度 L(S') 最大。
//       L(T) = 最大的 x，使 T 长度为 x 的前缀等于其长度为 x 后缀的翻转。
// 做法：先从两端剥去已经匹配的字符；对剩余核心串，分别正向、反向各做一次：
//       枚举删除的后缀长度 i，对剩余串二分最大长度 x，用前后缀哈希比较前缀 x 与对应反转子串；
//       两个方向取最大值，再加回剥掉的外层匹配对数。
// 复杂度：O(n log n) 哈希比较；|S|≤5e5，小写字母。
#include <bits/stdc++.h>
using namespace std;

using ull = unsigned long long;
const ull BASE = 131;

// 对串 x：枚举删后缀长度 i，二分剩余串的最长回文前后缀长度
int solve(const string &x) {
    int ln = (int)x.size();
    if (ln == 0) return 0;

    vector<ull> aa(ln + 2, 0), bb(ln + 2, 0), pw(ln + 2, 1);
    for (int i = 1; i <= ln; ++i) {
        aa[i] = aa[i - 1] * BASE + x[i - 1];
        bb[i] = bb[i - 1] * BASE + x[ln - i];  // 翻转串的前缀哈希
        pw[i] = pw[i - 1] * BASE;
    }
    auto gh = [&](const vector<ull> &h, int l, int r) {
        return h[r] - h[l - 1] * pw[r - l + 1];
    };

    int ans = 0;
    for (int i = 1; i < ln; ++i) {  // 删除长度为 i 的后缀
        int lo = 1, hi = (ln - i) / 2, best = 0;
        while (lo <= hi) {
            int mid = (lo + hi) / 2;
            if (gh(aa, 1, mid) == gh(bb, i + 1, i + mid)) {
                best = mid;
                lo = mid + 1;
            } else {
                hi = mid - 1;
            }
        }
        ans = max(ans, best);
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int n = (int)s.size();

    int l = 0, r = n - 1;
    while (l < r && s[l] == s[r]) {
        ++l;
        --r;
    }
    if (l >= r) {
        cout << l << "\n";
        return 0;
    }

    string s1 = s.substr(l, r - l + 1);
    string s2 = s1;
    reverse(s2.begin(), s2.end());

    cout << l + max(solve(s1), solve(s2)) << "\n";
    return 0;
}
