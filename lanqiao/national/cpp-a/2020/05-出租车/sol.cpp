/**
 * 蓝桥杯 第十一届国赛 C/C++ 大学 A 组 E 题 / B 组 H 题：出租车
 *
 * 做法：以「路口 + 驶入该路口的方向」为状态做 Dijkstra。
 * 灯控按「驶入该路口时的行进方向」判定：南北向驶入看南北灯，东西向驶入看东西灯；
 * 直行、左转需绿灯，右转、掉头不受灯控。
 * 家与订单位于「路口 A 到路口 B 之间道路中点的右侧」，即只能在 A->B 这条半边车道上行驶，
 * 因此到达中点必须先到入口路口 A、转向朝 B、再走半段；离开中点后继续走半段到 B。
 *
 * 注意：题面给出的 h_i / w_j 是「从 (1,1) 到第 i+1 个路口」的累计距离，需差分成相邻间距。
 */
#include <bits/stdc++.h>
using namespace std;

const double INF = 1e18;
int n, m;
vector<double> hh, ww;                 // hh[i]: 第 i 行与第 i+1 行之间道路长度
vector<vector<int>> G, R;              // 南北向 / 东西向绿灯时长
int di[4] = {-1, 0, 1, 0};             // 0 上(N) 1 右(E) 2 下(S) 3 左(W)
int dj[4] = {0, 1, 0, -1};

inline int opp(int d) { return (d + 2) & 3; }
inline int rgt(int d) { return (d + 1) & 3; }

// 从朝向 d 转到朝向 o 的转向类型：S 直行, U 掉头, R 右转, L 左转
inline char turnType(int d, int o) {
    if (o == d) return 'S';
    if (o == opp(d)) return 'U';
    if (o == rgt(d)) return 'R';
    return 'L';
}

// 在路口 (i,j) 于时刻 t 等到 ns 方向绿灯还需要多久
inline double waitTime(int i, int j, double t, bool ns) {
    double c = G[i][j] + R[i][j];
    double ph = fmod(t, c);
    if (ns) {
        if (ph < G[i][j] - 1e-12) return 0.0;
        return c - ph;
    } else {
        if (ph >= G[i][j] - 1e-12) return 0.0;
        return G[i][j] - ph;
    }
}

inline double edgeLen(int i, int j, int o) {
    if (o == 0) return hh[i - 1];
    if (o == 2) return hh[i];
    if (o == 1) return ww[j];
    return ww[j - 1];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    vector<long long> ch(n, 0), cw(m, 0);
    for (int i = 1; i <= n - 1; ++i) cin >> ch[i];
    for (int j = 1; j <= m - 1; ++j) cin >> cw[j];
    hh.assign(n, 0.0);
    ww.assign(m, 0.0);
    for (int i = 1; i <= n - 1; ++i) hh[i] = (double)(ch[i] - ch[i - 1]);   // 累计距离差分
    for (int j = 1; j <= m - 1; ++j) ww[j] = (double)(cw[j] - cw[j - 1]);

    G.assign(n + 1, vector<int>(m + 1, 0));
    R.assign(n + 1, vector<int>(m + 1, 0));
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j) cin >> G[i][j];
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j) cin >> R[i][j];

    int x1, y1, x2, y2;
    cin >> x1 >> y1 >> x2 >> y2;
    int q;
    cin >> q;
    vector<array<int, 8>> ord(q);
    for (auto &o : ord)
        for (int k = 0; k < 8; ++k) cin >> o[k];

    int W = m + 1;
    auto idx = [&](int i, int j, int d) { return ((i * W) + j) * 4 + d; };

    auto dirOf = [&](int ai, int aj, int bi, int bj) {
        if (bi == ai - 1) return 0;
        if (bj == aj + 1) return 1;
        if (bi == ai + 1) return 2;
        return 3;
    };
    auto halfLen = [&](int ai, int aj, int bi, int bj) {
        if (ai != bi) return hh[min(ai, bi)] / 2.0;
        return ww[min(aj, bj)] / 2.0;
    };

    vector<double> dist((n + 1) * (m + 1) * 4, INF);
    typedef pair<double, int> P;

    // 从 (si,sj) 以朝向 sd、时刻 st 出发的最短路，填 dist
    auto dijkstra = [&](int si, int sj, int sd, double st) {
        fill(dist.begin(), dist.end(), INF);
        priority_queue<P, vector<P>, greater<P>> pq;
        dist[idx(si, sj, sd)] = st;
        pq.push({st, idx(si, sj, sd)});
        while (!pq.empty()) {
            auto [t, id] = pq.top();
            pq.pop();
            if (t > dist[id] + 1e-12) continue;
            int d = id & 3, jog = id >> 2;
            int j = jog % W, i = jog / W;
            for (int o = 0; o < 4; ++o) {
                int ni = i + di[o], nj = j + dj[o];
                if (ni < 1 || ni > n || nj < 1 || nj > m) continue;
                char tt = turnType(d, o);
                double t2 = t;
                if (tt == 'S' || tt == 'L') t2 += waitTime(i, j, t, d == 0 || d == 2);
                t2 += edgeLen(i, j, o);
                int nid = idx(ni, nj, o);
                if (t2 < dist[nid] - 1e-12) {
                    dist[nid] = t2;
                    pq.push({t2, nid});
                }
            }
        }
    };

    // 到达 A->B 那条边中点（右侧车道）的最早时刻
    auto arrive = [&](int ax, int ay, int bx, int by) {
        double best = INF;
        int d = dirOf(ax, ay, bx, by);
        double hf = halfLen(ax, ay, bx, by);
        for (int dd = 0; dd < 4; ++dd) {
            double t = dist[idx(ax, ay, dd)];
            if (t >= INF / 2) continue;
            char tt = turnType(dd, d);
            if (tt == 'S' || tt == 'L') t += waitTime(ax, ay, t, dd == 0 || dd == 2);
            best = min(best, t + hf);
        }
        return best;
    };

    // 时刻 0 从家中点出发，沿 A->B 右侧车道到 B
    int hd = dirOf(x1, y1, x2, y2);
    int si = x2, sj = y2;                  // 家所在半边的终点
    double now = halfLen(x1, y1, x2, y2);   // 到达 B 的时刻，朝向 hd

    auto sameEdge = [&](const array<int, 4> &e, const array<int, 4> &f) {
        return e[0] == f[0] && e[1] == f[1] && e[2] == f[2] && e[3] == f[3];
    };

    for (auto &o : ord) {
        array<int, 4> pk = {o[0], o[1], o[2], o[3]};   // 上客半边
        array<int, 4> dp = {o[4], o[5], o[6], o[7]};   // 下客半边

        dijkstra(si, sj, hd, now);
        double tPick = arrive(pk[0], pk[1], pk[2], pk[3]);
        now = tPick + halfLen(pk[0], pk[1], pk[2], pk[3]);   // 载客后继续到半边另一端
        si = pk[2]; sj = pk[3]; hd = dirOf(pk[0], pk[1], pk[2], pk[3]);

        double tDrop;
        if (sameEdge(dp, pk)) {
            tDrop = tPick;                    // 上下客为同一中点：乘客原地下车
        } else {
            dijkstra(si, sj, hd, now);
            tDrop = arrive(dp[0], dp[1], dp[2], dp[3]);
        }
        now = tDrop + halfLen(dp[0], dp[1], dp[2], dp[3]);   // 下客后继续到半边另一端
        si = dp[2]; sj = dp[3]; hd = dirOf(dp[0], dp[1], dp[2], dp[3]);
    }

    dijkstra(si, sj, hd, now);
    // 到家即停在家的中点，arrive 返回的就是到家时刻，不能再加半段
    double tHome = arrive(x1, y1, x2, y2);

    printf("%.1f\n", tHome);
    return 0;
}
