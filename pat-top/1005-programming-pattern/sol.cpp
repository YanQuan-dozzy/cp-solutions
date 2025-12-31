#include <bits/stdc++.h>
using namespace std;

static vector<int> build_sa(const string& s) {
    int n = (int)s.size();
    vector<int> p(n), c(n), tmp(n);
    const int ALPHA = 257;
    vector<int> cnt(max(ALPHA, n), 0);

    // 初始按首字符计数排序
    for (int i = 0; i < n; ++i) ++cnt[(unsigned char)s[i]];
    for (int i = 1; i < ALPHA; ++i) cnt[i] += cnt[i - 1];
    for (int i = n - 1; i >= 0; --i) {
        int ch = (unsigned char)s[i];
        p[--cnt[ch]] = i;
    }

    c[p[0]] = 0;
    int classes = 1;
    for (int i = 1; i < n; ++i) {
        if ((unsigned char)s[p[i]] != (unsigned char)s[p[i - 1]]) ++classes;
        c[p[i]] = classes - 1;
    }

    // 倍增
    for (int h = 0; (1 << h) < n; ++h) {
        int len = 1 << h;

        for (int i = 0; i < n; ++i) {
            tmp[i] = p[i] - len;
            if (tmp[i] < 0) tmp[i] += n;
        }

        fill(cnt.begin(), cnt.begin() + classes, 0);
        for (int i = 0; i < n; ++i) ++cnt[c[tmp[i]]];
        for (int i = 1; i < classes; ++i) cnt[i] += cnt[i - 1];
        for (int i = n - 1; i >= 0; --i) {
            int v = tmp[i];
            p[--cnt[c[v]]] = v;
        }

        tmp[p[0]] = 0;
        int newClasses = 1;
        for (int i = 1; i < n; ++i) {
            int cur = p[i], prv = p[i - 1];
            int cur2 = cur + len; if (cur2 >= n) cur2 -= n;
            int prv2 = prv + len; if (prv2 >= n) prv2 -= n;

            if (c[cur] != c[prv] || c[cur2] != c[prv2]) ++newClasses;
            tmp[cur] = newClasses - 1;
        }

        c.swap(tmp);
        classes = newClasses;
        if (classes == n) break;
    }

    return p;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N)) return 0;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string text;
    getline(cin, text);

    // 兼容 Windows 换行
    if (!text.empty() && text.back() == '\r') text.pop_back();

    int L = (int)text.size();

    // 加一个唯一最小哨兵，方便构造后缀数组
    string s = text;
    s.push_back('\0');

    vector<int> sa = build_sa(s);
    sa.erase(sa.begin());  // 删除哨兵对应的后缀

    // Kasai 求 LCP
    vector<int> rank(L), lcp(L, 0);
    for (int i = 0; i < L; ++i) rank[sa[i]] = i;

    int h = 0;
    for (int i = 0; i < L; ++i) {
        int r = rank[i];
        if (r == 0) {
            h = 0;
            continue;
        }

        int j = sa[r - 1];
        while (i + h < L && j + h < L && text[i + h] == text[j + h]) ++h;

        lcp[r] = h;
        if (h) --h;
    }

    int bestCnt = -1;
    int bestPos = -1;

    // 按 SA 顺序扫描所有 LCP >= N 的极大段
    for (int i = 0; i < L; ) {
        int j = i + 1;
        while (j < L && lcp[j] >= N) ++j;

        int cnt = j - i;

        if (sa[i] + N <= L && cnt > bestCnt) {
            bestCnt = cnt;
            bestPos = sa[i];
        }

        i = j;
    }

    // 直接写出原字符串中的子串，保留空格等空白字符
    cout.write(text.data() + bestPos, N);
    cout << ' ' << bestCnt << '\n';

    return 0;
}
