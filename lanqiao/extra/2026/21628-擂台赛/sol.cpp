// 蓝桥 21628 擂台赛（2026 省赛 Java B 组 F）
// 记 S = 出战成功的选手集合。i 成功 <=> 出战那一刻 a_i 未被关闭，而擂台只有「本人成功离开」才会关闭，
// 所以 i∈S 要求 i 排在 a_i 之前；i∉S 要求 a_i∈S。于是可行 S 满足：
//   ① i∉S ⇒ a_i∈S；② S 内不含整环（函数图的环不能全在 S 里）。
// 被使用的擂台数在最优时可取到 |S|（每个成功者都去一个新擂台），故答案 = min|S|，在函数图上树形 DP + 环上枚举首点。
#include <bits/stdc++.h>
using namespace std;
static const int INF = 1 << 29;

int main() {
    int n;
    if (!(scanf("%d", &n) == 1)) return 0;
    vector<int> a(n + 1), indeg(n + 1, 0);
    for (int i = 1; i <= n; ++i) { scanf("%d", &a[i]); indeg[a[i]]++; }

    // inSum[v] = 孩子全部在 S 的代价和；bestSum[v] = 孩子各自取 min(在S, 不在S) 的代价和
    vector<int> inSum(n + 1, 0), bestSum(n + 1, 0);
    vector<int> q(n + 1); int head = 0, tail = 0;
    for (int v = 1; v <= n; ++v) if (indeg[v] == 0) q[tail++] = v;

    while (head < tail) {
        int v = q[head++];
        int fIn = 1 + bestSum[v];      // v∈S：自身计 1，孩子随意
        int fOut = inSum[v];           // v∉S：所有孩子必须在 S
        int p = a[v];
        inSum[p] += fIn;
        bestSum[p] += min(fIn, fOut);
        if (--indeg[p] == 0) q[tail++] = p;
    }

    long long total = 0;
    vector<char> vis(n + 1, 0);
    vector<int> cyc(n + 1);
    for (int s = 1; s <= n; ++s) {
        if (indeg[s] == 0 || vis[s]) continue;
        int k = 0, x = s;
        while (!vis[x]) { vis[x] = 1; cyc[k++] = x; x = a[x]; }
        auto cin_ = [&](int v) { return 1 + bestSum[v]; };
        auto cout_ = [&](int v) { return inSum[v]; };

        long long best = LLONG_MAX;
        for (int s0 = 0; s0 < 2; ++s0) {                 // 环首点的状态
            long long dp[2][2];                           // dp[前驱状态][环内是否已出现「不在 S」]
            for (int i = 0; i < 2; ++i) for (int j = 0; j < 2; ++j) dp[i][j] = LLONG_MAX;
            dp[s0][1 - s0] = s0 ? cin_(cyc[0]) : cout_(cyc[0]);
            for (int j = 1; j < k; ++j) {
                int v = cyc[j];
                long long nd[2][2];
                for (int i = 0; i < 2; ++i) for (int t = 0; t < 2; ++t) nd[i][t] = LLONG_MAX;
                for (int prev = 0; prev < 2; ++prev)
                    for (int has = 0; has < 2; ++has) {
                        if (dp[prev][has] == LLONG_MAX) continue;
                        for (int st = 0; st < 2; ++st) {
                            if (!prev && !st) continue;   // 前驱不在 S 时本点必须在 S
                            long long c = dp[prev][has] + (st ? cin_(v) : cout_(v));
                            int nh = has | (1 - st);
                            nd[st][nh] = min(nd[st][nh], c);
                        }
                    }
                for (int i = 0; i < 2; ++i) for (int t = 0; t < 2; ++t) dp[i][t] = nd[i][t];
            }
            for (int last = 0; last < 2; ++last)
                for (int has = 1; has < 2; ++has) {   // 环内至少有一个不在 S，否则整环都在 S（非法）
                    if (dp[last][has] == LLONG_MAX) continue;
                    if (!last && !s0) continue;        // 收尾边 last -> cyc[0]
                    best = min(best, dp[last][has]);
                }
            // 环长 1 的情形（a_i != i 时不会出现，稳妥处理）
            if (k == 1) best = min(best, 1LL);
        }
        total += best;
    }
    printf("%lld\n", total);
    return 0;
}
