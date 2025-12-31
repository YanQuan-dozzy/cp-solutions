#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// 输入给的是「点集」，不保证按凸包顺序排列，所以先按极角排序得到环序，
// 再在环序上做区间 DP 求最大面积的 n 边形。
int N, n;
vector<ll> X, Y;
vector<int> order;                 // 环序上的原始下标

int main() {
    if (scanf("%d %d", &N, &n) != 2) return 0;
    X.resize(N); Y.resize(N);
    for (int i = 0; i < N; ++i) {
        char a[64], b[64];
        scanf("%s %s", a, b);
        // 坐标是实数，统一放大 1e6 转成整数，避免精度丢分
        X[i] = (ll)llround(strtold(a, nullptr) * 1000000.0L);
        Y[i] = (ll)llround(strtold(b, nullptr) * 1000000.0L);
    }

    long double cx = 0, cy = 0;
    for (int i = 0; i < N; ++i) { cx += X[i]; cy += Y[i]; }
    cx /= N; cy /= N;

    order.resize(N);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int a, int b) {
        long double aa = atan2((long double)Y[a] - cy, (long double)X[a] - cx);
        long double bb = atan2((long double)Y[b] - cy, (long double)X[b] - cx);
        return aa < bb;
    });

    vector<ll> px(N), py(N);
    for (int i = 0; i < N; ++i) { px[i] = X[order[i]]; py[i] = Y[order[i]]; }
    auto crossAt = [&](int a, int b, int c) {
        return (px[b] - px[a]) * (py[c] - py[a]) - (py[b] - py[a]) * (px[c] - px[a]);
    };

    ll best = LLONG_MIN;
    vector<int> bestPoly;

    for (int a = 0; a < N; ++a) {
        vector<vector<ll>> dp(N, vector<ll>(n + 1, LLONG_MIN));
        vector<vector<int>> pre(N, vector<int>(n + 1, -1));
        for (int i = a + 1; i < N; ++i) dp[i][2] = 0;
        for (int k = 3; k <= n; ++k)
            for (int i = a + k - 1; i < N; ++i) {
                for (int j = a + k - 2; j < i; ++j) {
                    if (dp[j][k - 1] == LLONG_MIN) continue;
                    ll cand = dp[j][k - 1] + crossAt(a, j, i);
                    if (cand > dp[i][k]) { dp[i][k] = cand; pre[i][k] = j; }
                }
            }
        for (int i = a + n - 1; i < N; ++i) {
            if (dp[i][n] == LLONG_MIN) continue;
            ll area = llabs(dp[i][n]);
            if (area > best) {
                best = area;
                vector<int> poly;
                int cur = i, k = n;
                while (cur != -1 && k >= 2) { poly.push_back(cur); cur = pre[cur][k]; --k; }
                poly.push_back(a);
                bestPoly = poly;
            }
        }
    }

    vector<int> out;
    for (int v : bestPoly) out.push_back(order[v]);
    sort(out.begin(), out.end(), greater<int>());
    for (size_t i = 0; i < out.size(); ++i) printf(i ? " %d" : "%d", out[i]);
    printf("\n");
    return 0;
}
