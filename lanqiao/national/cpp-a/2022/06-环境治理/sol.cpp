// 环境治理（2178）
// n 个城市，每天治理一个城市（按 1..n 轮转），该城市与其它城市之间的路况值 -1，
// 但不能低于各自的下限 m[i][j]。求最少多少天能让所有城市两两最短路之和不超过 q。
// 单调性：天数越多路况越好、总和越小，可以二分答案。
// check(x)：先按轮数把每条路削弱到 max(下限, 原值-天数)，再跑 Floyd 求和比较。
// 复杂度：O(log(1e7) * n^3)
#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 110;
static const long long INF_DAYS = 10000010;

int n;
long long q;
int road[MAXN][MAXN];      // 初始路况
int limitRoad[MAXN][MAXN]; // 路况下限
int cur[MAXN][MAXN];       // 治理后的路况

// Floyd 求两两最短路之和
static long long totalDistance() {
    for (int k = 1; k <= n; ++k)
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j)
                cur[i][j] = min(cur[i][j], cur[i][k] + cur[k][j]);

    long long sum = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            sum += cur[i][j];
    return sum;
}

// 治理 days 天后是否达标
static bool feasible(long long days) {
    const long long rounds = days / n;      // 每个城市轮到的完整轮数
    const int extra = (int)(days % n);      // 前 extra 个城市多治理一天

    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            cur[i][j] = road[i][j];

    for (int i = 1; i <= n; ++i) {
        const long long reduce = rounds + (i <= extra ? 1 : 0);
        for (int j = 1; j <= n; ++j) {
            if (i == j) continue;
            cur[i][j] = max(limitRoad[i][j], (int)(cur[i][j] - reduce));
            cur[j][i] = cur[i][j];          // 道路是双向的
        }
    }
    return totalDistance() <= q;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j) cin >> road[i][j];
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j) cin >> limitRoad[i][j];

    // 一开始就全部压到下限也超预算 → 无解
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j) cur[i][j] = limitRoad[i][j];
    if (totalDistance() > q) { cout << -1 << '\n'; return 0; }

    long long lo = 0, hi = INF_DAYS;
    while (lo < hi) {
        long long mid = (lo + hi) >> 1;
        if (feasible(mid)) hi = mid;
        else lo = mid + 1;
    }
    cout << lo << '\n';
    return 0;
}
