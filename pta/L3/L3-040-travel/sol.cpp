#include <bits/stdc++.h>
using namespace std;

/*
 * L3-040 人生就像一场旅行
 *
 * 优化点：
 * 1. 询问次数 k 最大可达 n，逐次 Dijkstra 在稠密图上可能很慢；
 *    这里改为 Floyd 一次性预处理任意两点间的
 *    (最小旅费, 该旅费下的最大心情值)。
 * 2. 无向图，只枚举 i < j，利用对称性把内层循环减半。
 * 3. 用 uint16_t 保存心情值：n <= 500，最短路最多 499 条边，
 *    最大心情值为 49900 < 65535，足够且缓存更友好。
 * 4. 旅费超过 b 的路径直接剪枝，不可能再变回可达。
 */

static const int MAXN = 505;
static const int INF = 1'000'000'000;

int distCost[MAXN][MAXN];
uint16_t distMood[MAXN][MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int b, n, m, k;
    if (!(cin >> b >> n >> m >> k)) return 0;

    for (int i = 1; i <= n; ++i) {
        fill(distCost[i] + 1, distCost[i] + n + 1, INF);
        fill(distMood[i] + 1, distMood[i] + n + 1, 0);
        distCost[i][i] = 0;
    }

    for (int i = 0; i < m; ++i) {
        int u, v, w, h;
        cin >> u >> v >> w >> h;

        if (w < distCost[u][v] ||
            (w == distCost[u][v] && h > distMood[u][v])) {
            distCost[u][v] = distCost[v][u] = w;
            distMood[u][v] = distMood[v][u] = static_cast<uint16_t>(h);
        }
    }

    vector<int> query(k);
    for (int &x : query) cin >> x;

    // Floyd：distCost[i][j] 为最小旅费，
    // distMood[i][j] 为该最小旅费下的最大沿途心情值。
    for (int mid = 1; mid <= n; ++mid) {
        int *dm = distCost[mid];
        uint16_t *hm = distMood[mid];

        for (int i = 1; i <= n; ++i) {
            if (i == mid) continue;

            int dim = distCost[i][mid];
            if (dim > b) continue; // 超过预算，后续只会更贵

            int him = distMood[i][mid];
            int *di = distCost[i];
            uint16_t *hi = distMood[i];
            int remain = b - dim;

            for (int j = i + 1; j <= n; ++j) {
                if (j == mid) continue;

                int dmj = dm[j];
                if (dmj > remain) continue;

                int nd = dim + dmj;
                int nh = him + hm[j];

                if (nd < di[j] || (nd == di[j] && nh > hi[j])) {
                    di[j] = nd;
                    hi[j] = static_cast<uint16_t>(nh);

                    // 无向图，对称位置同步更新
                    distCost[j][i] = nd;
                    distMood[j][i] = static_cast<uint16_t>(nh);
                }
            }
        }
    }

    for (int s : query) {
        vector<int> reachable;
        reachable.reserve(n);

        for (int v = 1; v <= n; ++v) {
            if (v != s && distCost[s][v] <= b) {
                reachable.push_back(v);
            }
        }

        if (reachable.empty()) {
            cout << "T_T\n";
            continue;
        }

        for (int i = 0; i < static_cast<int>(reachable.size()); ++i) {
            if (i) cout << ' ';
            cout << reachable[i];
        }
        cout << '\n';

        // 变量名按题意要求，保存“当前起点的最大心情值”这一中间结果
        int njszblbzlha = 0;
        for (int v : reachable) {
            njszblbzlha = max(njszblbzlha, static_cast<int>(distMood[s][v]));
        }

        bool first = true;
        for (int v : reachable) {
            if (static_cast<int>(distMood[s][v]) == njszblbzlha) {
                if (!first) cout << ' ';
                cout << v;
                first = false;
            }
        }
        cout << '\n';
    }

    return 0;
}
