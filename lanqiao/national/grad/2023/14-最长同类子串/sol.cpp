// 最长同类子串（17141）
// 定义「同类」：把每个字符替换成「它到上一个相同字符的距离」（距离 ≥ k 时记 0），
// 两个长度相同的子串替换后完全一致即同类。求 s 与 t 的最长同类公共子串长度。
// 做法：二分答案 k；对 s 的每个长度 k 的窗口算上述距离数组的滚动哈希，丢进集合；
//       再扫 t 的窗口查表。哈希用 unsigned long long 自然溢出，滑动时按差值修正。
// 复杂度：O((n + m) log min(n, m))
#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 100010;
static const unsigned long long BASE = 101;

unsigned long long powBase[MAXN];
int prevSame[2][MAXN];      // 0 = s，1 = t：上一个相同字符的位置
int nextSame[2][MAXN];      // 下一个相同字符的位置

// 预处理「上一个 / 下一个相同字符」
static void buildLink(const string &text, int id) {
    int last[26];
    fill(last, last + 26, -1);
    const int n = (int)text.size();
    for (int i = 0; i < n; ++i) { prevSame[id][i] = -1; nextSame[id][i] = -1; }

    for (int i = 0; i < n; ++i) {
        int c = text[i] - 'a';
        prevSame[id][i] = last[c];
        if (last[c] != -1) nextSame[id][last[c]] = i;
        last[c] = i;
    }
}

// 长度为 k 时，s 的所有窗口指纹是否与 t 的某个窗口相同
static bool hasCommonWindow(const string &s, const string &t, int k) {
    unordered_set<unsigned long long> pool;
    unsigned long long code = 0;

    // 把 s 的窗口指纹收进集合
    for (int i = 0; i < (int)s.size(); ++i) {
        int gap = (prevSame[0][i] != -1 && i - prevSame[0][i] < k) ? i - prevSame[0][i] : 0;
        code = code * BASE + gap;

        if (i + 1 >= k) {
            pool.insert(code);
            int left = i - k + 1;
            if (nextSame[0][left] != -1 && nextSame[0][left] <= i)
                code -= (unsigned long long)(nextSame[0][left] - left) *
                        powBase[i - nextSame[0][left]];
        }
    }

    // 扫 t 的窗口
    code = 0;
    for (int i = 0; i < (int)t.size(); ++i) {
        int gap = (prevSame[1][i] != -1 && i - prevSame[1][i] < k) ? i - prevSame[1][i] : 0;
        code = code * BASE + gap;

        if (i + 1 >= k) {
            if (pool.count(code)) return true;
            int left = i - k + 1;
            if (nextSame[1][left] != -1 && nextSame[1][left] <= i)
                code -= (unsigned long long)(nextSame[1][left] - left) *
                        powBase[i - nextSame[1][left]];
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    powBase[0] = 1;
    for (int i = 1; i < MAXN; ++i) powBase[i] = powBase[i - 1] * BASE;

    string s, t;
    cin >> s >> t;
    buildLink(s, 0);
    buildLink(t, 1);

    int best = -1;
    int lo = 1, hi = min((int)s.size(), (int)t.size());
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (hasCommonWindow(s, t, mid)) { best = mid; lo = mid + 1; }
        else hi = mid - 1;
    }
    cout << best << '\n';
    return 0;
}
