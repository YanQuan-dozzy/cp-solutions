// 蓝桥杯 2020 国赛 C/C++ B 组 · F · 游园安排
// 做法：把连续串拆成若干游客名字；求严格递增最长子序列（LIS）。
//       先从右往左用树状树状维护“后缀中比当前名字大的最长链长”，得到 dpStart[i]；
//       再按字典序贪心构造：每一步在合法候选里选名字最小（同名取最靠前）的方案。
// 复杂度：DP O(N log N)；重建 O(N·L)（L 为 LIS 长度），名字长度 ≤ 10，总输入 ≤ 10^6。
#include <bits/stdc++.h>
using namespace std;

// 前缀最大值树状数组
struct FenwickMax {
    int n;
    vector<int> t;
    FenwickMax(int n) : n(n), t(n + 1, 0) {}
    void upd(int i, int v) {
        for (; i <= n; i += i & -i) t[i] = max(t[i], v);
    }
    int qry(int i) {
        int r = 0;
        for (; i > 0; i -= i & -i) r = max(r, t[i]);
        return r;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    // 拆分名字：大写字母开头，后面跟小写字母
    vector<string> names;
    string cur;
    for (char c : s) {
        if (isupper((unsigned char)c)) {
            if (!cur.empty()) names.push_back(cur);
            cur.clear();
        }
        cur.push_back(c);
    }
    if (!cur.empty()) names.push_back(cur);

    int N = (int)names.size();

    // 名字离散化（字典序排名）
    vector<string> sorted = names;
    sort(sorted.begin(), sorted.end());
    sorted.erase(unique(sorted.begin(), sorted.end()), sorted.end());
    int U = (int)sorted.size();

    vector<int> rank(N), revRank(N);
    for (int i = 0; i < N; ++i) {
        rank[i] = int(lower_bound(sorted.begin(), sorted.end(), names[i]) - sorted.begin()) + 1;
        revRank[i] = U + 1 - rank[i];
    }

    // dpStart[i]：从 i 开始的最长递增子序列长度
    vector<int> dpStart(N, 1);
    FenwickMax fw(U);
    for (int i = N - 1; i >= 0; --i) {
        // 排名严格更大的后缀，对应反排名的前缀
        int bigger = fw.qry(revRank[i] - 1);
        dpStart[i] = bigger + 1;
        fw.upd(revRank[i], dpStart[i]);
    }

    int L = 0;
    for (int x : dpStart) L = max(L, x);

    // 字典序贪心重建：每一步选合法候选中名字最小（同名取下标最小）的
    vector<string> answer;
    int prevIdx = -1, prevRank = 0;
    for (int step = L; step >= 1; --step) {
        int best = -1;
        for (int j = prevIdx + 1; j < N; ++j) {
            if (rank[j] > prevRank && dpStart[j] == step) {
                if (best == -1 || names[j] < names[best] ||
                    (names[j] == names[best] && j < best))
                    best = j;
            }
        }
        answer.push_back(names[best]);
        prevIdx = best;
        prevRank = rank[best];
    }

    for (const string &name : answer) cout << name;
    cout << "\n";
    return 0;
}
