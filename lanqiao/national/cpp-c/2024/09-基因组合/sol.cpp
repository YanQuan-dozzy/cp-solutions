// 蓝桥杯 2024 国赛 C/C++ C 组 · I · 基因组合
// 题意：两人先后各选一个基因（异或组合）。先手激进(最大化)、后手稳健(最小化)。
//       输出：小蓝先选时的最大异或值；小桥先选时的最小异或值。
// 做法：对每个基因 i：
//       - 最小异或伙伴：排序后只可能是相邻元素，取前驱/后继异或较小者；
//       - 最大异或伙伴：01 字典树按位贪心取相反位。
//       答案一 = max_i minXor(i)；答案二 = min_i maxXor(i)。
// 复杂度 O(n·30)。
#include <bits/stdc++.h>
using namespace std;

struct Trie {
    struct Node { int ch[2] = {0, 0}; int cnt = 0; };
    vector<Node> tr;
    Trie() { tr.emplace_back(); }
    void insert(int x) {
        int u = 0;
        ++tr[u].cnt;
        for (int b = 29; b >= 0; --b) {
            int bit = (x >> b) & 1;
            if (!tr[u].ch[bit]) {
                tr[u].ch[bit] = (int)tr.size();
                tr.emplace_back();
            }
            u = tr[u].ch[bit];
            ++tr[u].cnt;
        }
    }
    int maxXor(int x) {
        int u = 0, ans = 0;
        for (int b = 29; b >= 0; --b) {
            int bit = (x >> b) & 1, want = 1 - bit;
            int nxt = tr[u].ch[want];
            if (nxt && tr[nxt].cnt > 0) {
                ans |= (1 << b);
                u = nxt;
            } else {
                u = tr[u].ch[bit];
            }
        }
        return ans;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n), sorted;
    for (auto &x : a) cin >> x;
    sorted = a;
    sort(sorted.begin(), sorted.end());

    Trie trie;
    for (int x : a) trie.insert(x);

    vector<int> minXor(n), maxXor(n);
    for (int i = 0; i < n; ++i) {
        int pos = lower_bound(sorted.begin(), sorted.end(), a[i]) - sorted.begin();
        int mn = INT_MAX;
        if (pos > 0) mn = min(mn, a[i] ^ sorted[pos - 1]);
        if (pos + 1 < n) mn = min(mn, a[i] ^ sorted[pos + 1]);
        minXor[i] = mn;
        maxXor[i] = trie.maxXor(a[i]);
    }

    int ans1 = *max_element(minXor.begin(), minXor.end());
    int ans2 = *min_element(maxXor.begin(), maxXor.end());
    cout << ans1 << " " << ans2 << "\n";
    return 0;
}
