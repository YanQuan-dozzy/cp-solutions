// 游园安排（1024）—— C++ 重写版
// 1) 按「大写字母开头 + 后续小写字母」切成名字；
// 2) 求 len[i] = 从 i 开始的最长严格递增子序列长度（树状数组按字典序排名倒序求后缀最大值）；
// 3) 逐位贪心重建：第 k 位（还剩 k 个）在所有「下标 > 上一次选中、排名 > 上一次排名、len == k」的
//    候选里取名字最小者；同名取下标最靠前者（留出更多后续选择空间），保证序列字典序最小。
// 复杂度 O(n log n)，n 为名字个数。
#include <bits/stdc++.h>
using namespace std;

static inline int lowerName(const string &s, int a, int b, int lenA, int lenB) {
    return s.compare(a, lenA, s, b, lenB);
}

int main() {
    string s;
    {
        // 输入可能很长（1e6），一次性读入
        s.reserve(1 << 20);
        char buf[1 << 16];
        size_t got;
        while ((got = fread(buf, 1, sizeof(buf), stdin)) > 0) s.append(buf, got);
    }
    // 去掉行末空白
    while (!s.empty() && (s.back() == '\n' || s.back() == '\r' || s.back() == ' ' || s.back() == '\t')) s.pop_back();
    if (s.empty()) return 0;

    // 切名字
    vector<int> off, len;
    for (int i = 0, n = (int)s.size(); i < n;) {
        int j = i + 1;
        while (j < n && s[j] >= 'a' && s[j] <= 'z') ++j;
        off.push_back(i);
        len.push_back(j - i);
        i = j;
    }
    const int n = (int)off.size();

    // 按字典序排名
    vector<int> idx(n);
    iota(idx.begin(), idx.end(), 0);
    sort(idx.begin(), idx.end(), [&](int a, int b) {
        int c = lowerName(s, off[a], off[b], len[a], len[b]);
        return c != 0 ? c < 0 : a < b;
    });
    vector<int> rk(n);
    int m = 0;
    for (int i = 0; i < n; ++i) {
        if (i == 0 || lowerName(s, off[idx[i - 1]], off[idx[i]], len[idx[i - 1]], len[idx[i]]) != 0) ++m;
        rk[idx[i]] = m;
    }

    // len[i]：从 i 开始的最长递增子序列长度；按排名倒序落到树状数组上取前缀最大
    vector<int> bit(m + 1, 0);
    vector<int> L(n, 1);
    auto qry = [&](int x) { int r = 0; for (; x > 0; x -= x & -x) r = max(r, bit[x]); return r; };
    auto upd = [&](int x, int v) { for (; x <= m; x += x & -x) bit[x] = max(bit[x], v); };
    int best = 0;
    for (int i = n - 1; i >= 0; --i) {
        int rev = m - rk[i] + 1;              // 排名严格更大 => 反排名严格更小
        L[i] = 1 + qry(rev - 1);
        upd(rev, L[i]);
        best = max(best, L[i]);
    }

    // 按 len 分桶：每个桶内 (排名, 下标) 排序，下标升序；再用线段树存「每个排名的最大下标」找字典序最小可行名字
    
    vector<vector<int>> bucketPos(best + 2);   // 桶内按排名分段的起始位置
    vector<vector<int>> bucketIdx(best + 2);   // 排序后的下标（同桶内按 排名, 下标 升序）
    vector<int> cnt(best + 2, 0);
    for (int i = 0; i < n; ++i) ++cnt[L[i]];
    for (int k = 1; k <= best; ++k) { bucketIdx[k].reserve(cnt[k]); bucketPos[k].reserve(cnt[k] + 1); }
    for (int i = 0; i < n; ++i) bucketIdx[L[i]].push_back(i);
    for (int k = 1; k <= best; ++k) {
        sort(bucketIdx[k].begin(), bucketIdx[k].end(), [&](int a, int b) { return rk[a] != rk[b] ? rk[a] < rk[b] : a < b; });
        auto &v = bucketIdx[k];
        bucketPos[k].push_back(0);
        for (size_t p = 1; p <= v.size(); ++p)
            if (p == v.size() || rk[v[p]] != rk[v[p - 1]]) bucketPos[k].push_back((int)p);
    }
    // 每个桶的线段树：叶子 i 存第 i 段的「该排名最大下标」
    vector<vector<int>> seg(best + 2);
    for (int k = 1; k <= best; ++k) {
        int segs = (int)bucketPos[k].size() - 1;
        int sz = 1;
        while (sz < segs) sz <<= 1;
        seg[k].assign(2 * sz, -1);
        auto &v = bucketIdx[k];
        for (int i = 0; i < segs; ++i) seg[k][sz + i] = v[bucketPos[k][i + 1] - 1];  // 段内最大下标（下标升序，末元素最大）
        for (int i = sz - 1; i >= 1; --i) seg[k][i] = max(seg[k][i << 1], seg[k][i << 1 | 1]);
        seg[k].push_back(sz);  // 末尾存 sz，便于取用
    }

    string out;
    out.reserve(s.size());
    int pos = -1, lastRank = 0;
    for (int k = best; k >= 1; --k) {
        auto &v = bucketIdx[k];
        auto &P = bucketPos[k];
        int segs = (int)P.size() - 1;
        int sz = seg[k].back();
        // 第一个「排名 > lastRank」的段号
        int lo = 0, hi = segs;  // 段号 i 的排名 = rk[v[P[i]]]
        while (lo < hi) {
            int mid = (lo + hi) >> 1;
            if (rk[v[P[mid]]] > lastRank) hi = mid; else lo = mid + 1;
        }
        int from = lo;
        // 线段树上找 [from, segs) 里最左的「该段最大下标 > pos」的段（递归下降，保证是按排名从小到大）
        function<int(int, int, int)> findFirst = [&](int node, int nl, int nr) -> int {
            if (nr <= from || seg[k][node] <= pos) return -1;
            if (nr - nl == 1) return nl;
            int mid = (nl + nr) >> 1;
            int l = findFirst(node << 1, nl, mid);
            if (l >= 0) return l;
            return findFirst(node << 1 | 1, mid, nr);
        };
        int leaf = (from < segs) ? findFirst(1, 0, sz) : -1;
        if (leaf < 0) break;  // 理论上不会发生
        // 段内取第一个下标 > pos 的（下标升序）
        int a = P[leaf], b = P[leaf + 1];
        int p2 = (int)(upper_bound(v.begin() + a, v.begin() + b, pos) - v.begin());
        int chosen = v[p2];
        out.append(s, off[chosen], len[chosen]);
        pos = chosen;
        lastRank = rk[chosen];
    }
    fwrite(out.data(), 1, out.size(), stdout);
    fputc('\n', stdout);
    return 0;
}
