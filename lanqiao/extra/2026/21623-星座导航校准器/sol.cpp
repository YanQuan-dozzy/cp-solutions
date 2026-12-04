// 蓝桥 21623 星座导航校准器（2026 省赛 Java B 组 G）
// N<=15：枚举全部子集（|S|>=K），判连通（R 内可达），精度 = sum p + sum p_i p_j / sqrt(d^2+1) - sum [d<T](T-d)min(p_i,p_j)，向下取整。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, K, R, T;
    if (!(cin >> N >> K >> R >> T)) return 0;
    vector<long long> x(N), y(N), p(N);
    for (int i = 0; i < N; ++i) cin >> x[i] >> y[i] >> p[i];

    int n2 = N * N;
    vector<double> d(n2), pen(n2), bon(n2);
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j) {
            double dx = (double)(x[i] - x[j]), dy = (double)(y[i] - y[j]);
            double dd = sqrt(dx * dx + dy * dy);
            d[i * N + j] = dd;
            pen[i * N + j] = dd < T ? (T - dd) * (double)min(p[i], p[j]) : 0.0;
            bon[i * N + j] = (double)p[i] * (double)p[j] / sqrt(dd * dd + 1.0);
        }

    double best = -1e18;
    bool any = false;
    for (int mask = 1; mask < (1 << N); ++mask) {
        if (__builtin_popcount((unsigned)mask) < K) continue;
        // 连通性：从最低位出发在 S 内 BFS（距离 <= R 可直接通信）
        int start = __builtin_ctz((unsigned)mask);
        int vis = 1 << start, queue_[16], head = 0, tail = 0;
        queue_[tail++] = start;
        while (head < tail) {
            int u = queue_[head++];
            for (int v = 0; v < N; ++v)
                if ((mask >> v & 1) && !(vis >> v & 1) && d[u * N + v] <= (double)R) {
                    vis |= 1 << v;
                    queue_[tail++] = v;
                }
        }
        if (vis != mask) continue;
        double base = 0, geo = 0, pl = 0;
        for (int i = 0; i < N; ++i) if (mask >> i & 1) {
            base += (double)p[i];
            for (int j = i + 1; j < N; ++j) if (mask >> j & 1) {
                geo += bon[i * N + j];
                pl += pen[i * N + j];
            }
        }
        double tot = base + geo - pl;
        if (!any || tot > best) { best = tot; any = true; }
    }
    if (!any) { cout << 0 << "\n"; return 0; }
    cout << (long long)(best + 1e-9) << "\n";
    return 0;
}
