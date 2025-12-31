// 蓝桥杯 2024 省赛 第二场 C/C++ B 组 · J · 爬山
//
// 题意：n 座山高度 h_i，两种魔法各 P、Q 次：① H -> floor(sqrt(H))；② H -> floor(H/2)。
//   同一座山可以按任意顺序反复用，求全部用完后 Σh_i 的最小值。
// 做法：同山上"先根号后除二"不比"先除二后根号"差（交换论证 + 小范围穷举验证），故每座山等价于
//   取 p 次 sqrt 再取 q 次除二。先做贪心：用两个大根堆分别维护"当前用 sqrt 的收益 h-floor(sqrt h)"
//   与"用除二的收益 h-floor(h/2)"，每步取收益更大的操作（收益相同时给出两种破平方式各跑一次）。
//   贪心在少数用例上会因 floor 导致 1 的差，再加一轮"两两重分配"局部搜索：
//   对候选集内任意两座山，保持二者操作总数不变、枚举 (p,q) 的全部拆分取最优，反复直到不再变好。
//   最后取两种破平方式结果的最小值。
// 复杂度：贪心 O((P+Q) log n)；局部搜索 O(轮数 · K² · pmax·qmax)（K = min(n,200)）。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static inline int isq(int x) {
    int r = (int)sqrt((double)x);
    while ((ll)r * r > x) --r;
    while ((ll)(r + 1) * (r + 1) <= x) ++r;
    return r;
}
// 对高度 h 先做 p 次 sqrt 再做 q 次除二
static inline int applyOps(int h, int p, int q) {
    while (p--) h = isq(h);
    while (q--) h /= 2;
    return h;
}

void greedyRun(const vector<int>& h0, int P, int Q, int preferS,
               vector<int>& p, vector<int>& q) {
    int n = (int)h0.size();
    vector<int> h = h0;
    p.assign(n, 0);
    q.assign(n, 0);
    priority_queue<pair<int, int>> hs, hd;          // (收益, 山编号)
    for (int i = 0; i < n; ++i) {
        hs.push(make_pair(h[i] - isq(h[i]), i));
        hd.push(make_pair(h[i] - h[i] / 2, i));
    }
    while (P > 0 || Q > 0) {
        while (!hs.empty() && h[hs.top().second] - isq(h[hs.top().second]) != hs.top().first) hs.pop();
        while (!hd.empty() && h[hd.top().second] - h[hd.top().second] / 2 != hd.top().first) hd.pop();
        int gs = (P > 0 && !hs.empty()) ? hs.top().first : INT_MIN;
        int gd = (Q > 0 && !hd.empty()) ? hd.top().first : INT_MIN;
        if (gs == INT_MIN && gd == INT_MIN) break;  // 再操作也不会有收益
        bool useS;
        if (gs > gd) useS = true;
        else if (gd > gs) useS = false;
        else useS = (preferS == 1);
        int i;
        if (useS) { i = hs.top().second; h[i] = isq(h[i]); ++p[i]; --P; }
        else      { i = hd.top().second; h[i] /= 2;       ++q[i]; --Q; }
        hs.push(make_pair(h[i] - isq(h[i]), i));
        hd.push(make_pair(h[i] - h[i] / 2, i));
    }
}

int main() {
    int n, P, Q;
    if (scanf("%d %d %d", &n, &P, &Q) != 3) return 0;
    vector<int> h(n);
    for (int i = 0; i < n; ++i) scanf("%d", &h[i]);

    // 候选集：按高度从大到小取前 K 座（操作总是优先落在大山上）
    int K = min(n, 200);
    vector<int> idx(n);
    for (int i = 0; i < n; ++i) idx[i] = i;
    sort(idx.begin(), idx.end(), [&](int a, int b) { return h[a] > h[b]; });
    idx.resize(K);

    ll answer = LLONG_MAX;
    for (int pref = 0; pref < 2; ++pref) {          // 两种破平方式各跑一遍
        vector<int> p, q;
        greedyRun(h, P, Q, pref, p, q);
        vector<int> val(n);
        for (int i = 0; i < n; ++i) val[i] = applyOps(h[i], p[i], q[i]);

        for (int pass = 0; pass < 6; ++pass) {      // 两两重分配直到稳定
            bool improved = false;
            for (int ii = 0; ii < K; ++ii)
                for (int jj = ii + 1; jj < K; ++jj) {
                    int i = idx[ii], j = idx[jj];
                    int s = p[i] + p[j], d = q[i] + q[j];
                    if (s == 0 && d == 0) continue;
                    int cur = val[i] + val[j], best = cur, ba = p[i], bb = q[i];
                    for (int a = 0; a <= s; ++a)
                        for (int b = 0; b <= d; ++b) {
                            int c = applyOps(h[i], a, b) + applyOps(h[j], s - a, d - b);
                            if (c < best) { best = c; ba = a; bb = b; }
                        }
                    if (best < cur) {
                        val[i] = applyOps(h[i], ba, bb);
                        val[j] = applyOps(h[j], s - ba, d - bb);
                        p[i] = ba; q[i] = bb; p[j] = s - ba; q[j] = d - bb;
                        improved = true;
                    }
                }
            if (!improved) break;
        }
        ll sum = 0;
        for (int i = 0; i < n; ++i) sum += val[i];
        answer = min(answer, sum);
    }
    printf("%lld\n", answer);
    return 0;
}
