#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int N, n;
vector<ll> X, Y;
vector<vector<ll>> dp;      // dp[i][k] 以 a 为锚点、终点 i、共 k 个顶点的最大有向面积和
vector<vector<int>> pre;

static inline ll tri(int a, int b, int c) {
    // 2 倍三角形面积（有向）
    return (X[b] - X[a]) * (Y[c] - Y[a]) - (Y[b] - Y[a]) * (X[c] - X[a]);
}

int main() {
    scanf("%d %d", &N, &n);
    X.resize(N); Y.resize(N);
    for (int i = 0; i < N; ++i) {
        char buf[64];
        scanf("%s", buf);
        X[i] = llround(atof(buf) * 10.0);
        scanf("%s", buf);
        Y[i] = llround(atof(buf) * 10.0);
    }

    // 判断多边形整体走向：用鞋带公式
    ll s = 0;
    for (int i = 0; i < N; ++i) s += X[i] * Y[(i + 1) % N] - X[(i + 1) % N] * Y[i];
    int sign = (s >= 0) ? 1 : -1;

    ll best = LLONG_MIN;
    vector<int> bestPoly;

    for (int a = 0; a < N; ++a) {
        dp.assign(N, vector<ll>(n + 1, LLONG_MIN));
        pre.assign(N, vector<int>(n + 1, -1));
        for (int i = a + 1; i < N; ++i) {
            if (n == 2) { dp[i][2] = 0; }
            else dp[i][2] = 0;                   // 两个顶点：还没有三角形
        }
        for (int k = 3; k <= n; ++k) {
            for (int i = a + k - 1; i < N; ++i) {
                for (int j = a + k - 2; j < i; ++j) {
                    if (dp[j][k - 1] == LLONG_MIN) continue;
                    ll cand = dp[j][k - 1] + sign * tri(a, j, i);
                    if (cand > dp[i][k]) { dp[i][k] = cand; pre[i][k] = j; }
                }
            }
        }
        if (n == 1) continue;
        for (int i = a + n - 1; i < N; ++i) {
            if (dp[i][n] == LLONG_MIN) continue;
            if (dp[i][n] > best) {
                best = dp[i][n];
                vector<int> poly;
                int cur = i, k = n;
                while (cur != -1 && k >= 2) { poly.push_back(cur); cur = pre[cur][k]; --k; }
                poly.push_back(a);
                sort(poly.begin(), poly.end(), greater<int>());
                bestPoly = poly;
            }
        }
    }

    for (size_t i = 0; i < bestPoly.size(); ++i)
        printf(i ? " %d" : "%d", bestPoly[i]);
    printf("\n");
    return 0;
}
