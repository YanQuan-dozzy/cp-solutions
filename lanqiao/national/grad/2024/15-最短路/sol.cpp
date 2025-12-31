// 蓝桥杯 2024 国赛 研究生组 · O · 最短路
// 恰好经过 c 条边的最短路，且至多可将一条边权整除 2。
// 拆成两层状态：f=0 优惠券未用，f=1 已用；在 min-plus（取最短路）意义下做矩阵快速幂。
// 预处理 T 的 2^k 次幂，每次询问用行向量乘矩阵。复杂度预处理 O((2n)^3 log c)，询问 O((2n)^2 log c)。
#include <bits/stdc++.h>
using namespace std;

const long long INF = 4e18;

int S;
using Matrix = vector<vector<long long>>;

Matrix mul(const Matrix &A, const Matrix &B) {
    Matrix C(S, vector<long long>(S, INF));
    for (int i = 0; i < S; ++i)
        for (int k = 0; k < S; ++k) {
            if (A[i][k] >= INF) continue;
            for (int j = 0; j < S; ++j) {
                if (B[k][j] >= INF) continue;
                C[i][j] = min(C[i][j], A[i][k] + B[k][j]);
            }
        }
    return C;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    S = 2 * n;

    Matrix T(S, vector<long long>(S, INF));
    for (int u = 0; u < n; ++u) {
        for (int v = 0; v < n; ++v) {
            long long w;
            cin >> w;
            if (w == 0) continue;
            // 未用券 -> 未用券：原权
            T[u * 2 + 0][v * 2 + 0] = min(T[u * 2 + 0][v * 2 + 0], w);
            // 未用券 -> 已用券：本条边整除 2
            T[u * 2 + 0][v * 2 + 1] = min(T[u * 2 + 0][v * 2 + 1], w / 2);
            // 已用券 -> 已用券：原权
            T[u * 2 + 1][v * 2 + 1] = min(T[u * 2 + 1][v * 2 + 1], w);
        }
    }

    // 预处理 T^(2^k)
    vector<Matrix> pw(31);
    pw[0] = T;
    for (int k = 1; k <= 30; ++k) pw[k] = mul(pw[k - 1], pw[k - 1]);

    int m;
    cin >> m;
    while (m--) {
        int a, b;
        long long c;
        cin >> a >> b >> c;
        --a; --b;

        vector<long long> v(S, INF);
        v[a * 2 + 0] = 0;  // 起点：券未用

        for (int k = 0; k <= 30; ++k) {
            if (!((c >> k) & 1)) continue;
            vector<long long> nv(S, INF);
            for (int i = 0; i < S; ++i) {
                if (v[i] >= INF) continue;
                for (int j = 0; j < S; ++j) {
                    if (pw[k][i][j] >= INF) continue;
                    nv[j] = min(nv[j], v[i] + pw[k][i][j]);
                }
            }
            v.swap(nv);
        }

        long long ans = min(v[b * 2 + 0], v[b * 2 + 1]);
        cout << (ans >= INF ? -1 : ans) << "\n";
    }
    return 0;
}
