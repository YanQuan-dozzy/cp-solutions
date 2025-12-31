// L3-007 天梯地图 —— 深度优化版
//
// 算法与 sol.cpp 逐行等价：两遍字典序 Dijkstra（(time,length) / (length,边数)），
// 优先队列仍是 tuple<ll,ll,int> + greater，保证并列时的取舍与基线完全一致。
// 只做三处工程改动：
//   1) fread 全量缓冲 + 手写整数扫描（题面最坏 M 达 10^5 量级，scanf 占了 99% 时间）；
//   2) vector<vector<tuple<int,int,int>>> 换成 CSR 前向星（一次性定长分配，无 10^5 次 push_back）；
//   3) 路径与输出走静态数组，去掉临时 vector 的反复分配。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

namespace io {

constexpr size_t BS = 1 << 16;
static char ibuf[BS];
static char* ip = ibuf;
static char* iend = ibuf;

inline bool refill() {
    size_t got = fread(ibuf, 1, BS, stdin);
    ip = ibuf;
    iend = ibuf + got;
    return got != 0;
}

inline int nextInt() {  // 跳过非数字字符，读下一个非负整数；EOF 返回 -1
    for (;;) {
        if (ip >= iend && !refill()) return -1;
        char c = *ip;
        if (c >= '0' && c <= '9') break;
        ++ip;
    }
    int v = 0;
    for (;;) {
        if (ip >= iend && !refill()) return v;
        char c = *ip;
        if (c < '0' || c > '9') { ++ip; return v; }
        v = v * 10 + (c - '0');
        ++ip;
    }
}

}  // namespace io

int main() {
    int n = io::nextInt(), m = io::nextInt();
    if (n <= 0) return 0;

    // CSR 前向星：先数度，再前缀和定位，最后按输入顺序填充（每个点内部的边序与基线无关）
    vector<int> deg(n + 1, 0);
    vector<int> eu(m), ev(m), eo(m), el(m), et(m);
    for (int i = 0; i < m; ++i) {
        eu[i] = io::nextInt();
        ev[i] = io::nextInt();
        eo[i] = io::nextInt();
        el[i] = io::nextInt();
        et[i] = io::nextInt();
        ++deg[eu[i]];
        if (!eo[i]) ++deg[ev[i]];
    }
    int st = io::nextInt(), ed = io::nextInt();

    vector<int> head(n + 1, 0);
    for (int i = 0; i < n; ++i) head[i + 1] = head[i] + deg[i];
    vector<int> cur(head.begin(), head.end() - 1);
    int tot = head[n];
    vector<int> to(tot), wl(tot), wt(tot);
    for (int i = 0; i < m; ++i) {
        int u = eu[i], v = ev[i], p = cur[u]++;
        to[p] = v; wl[p] = el[i]; wt[p] = et[i];
        if (!eo[i]) {
            p = cur[v]++;
            to[p] = u; wl[p] = el[i]; wt[p] = et[i];
        }
    }

    const ll INF = (ll)4e18;
    vector<ll> d1(n), d2(n);
    vector<int> pf(n), ps(n);

    auto dijkstra = [&](bool byTime, vector<int>& prev, ll& totalPrimary) {
        for (int i = 0; i < n; ++i) { d1[i] = INF; d2[i] = INF; prev[i] = -1; }
        priority_queue<tuple<ll, ll, int>, vector<tuple<ll, ll, int>>,
                       greater<tuple<ll, ll, int>>> pq;
        d1[st] = 0; d2[st] = 0;
        pq.push({0, 0, st});
        while (!pq.empty()) {
            ll c1, c2; int u;
            tie(c1, c2, u) = pq.top(); pq.pop();
            if (c1 != d1[u] || c2 != d2[u]) continue;
            for (int i = head[u]; i < head[u + 1]; ++i) {
                int v = to[i];
                ll a1 = byTime ? (ll)wt[i] : (ll)wl[i];
                ll a2 = byTime ? (ll)wl[i] : 1;
                ll n1 = c1 + a1, n2 = c2 + a2;
                if (n1 < d1[v] || (n1 == d1[v] && n2 < d2[v])) {
                    d1[v] = n1; d2[v] = n2; prev[v] = u;
                    pq.push({n1, n2, v});
                }
            }
        }
        totalPrimary = d1[ed];
    };

    ll T, D;
    dijkstra(true, pf, T);
    dijkstra(false, ps, D);

    static int pathF[505], pathS[505];
    int nf = 0, ns = 0;
    for (int v = ed; v != -1; v = pf[v]) pathF[nf++] = v;
    for (int i = 0; i < nf / 2; ++i) swap(pathF[i], pathF[nf - 1 - i]);
    for (int v = ed; v != -1; v = ps[v]) pathS[ns++] = v;
    for (int i = 0; i < ns / 2; ++i) swap(pathS[i], pathS[ns - 1 - i]);

    bool same = (nf == ns);
    for (int i = 0; same && i < nf; ++i) same = (pathF[i] == pathS[i]);

    char obuf[8192];
    char* w = obuf;
    auto putPath = [&](const int* p, int len) {
        for (int i = 0; i < len; ++i) {
            if (i) { *w++ = ' '; *w++ = '='; *w++ = '>'; *w++ = ' '; }
            w += sprintf(w, "%d", p[i]);
        }
    };
    if (same) {
        w += sprintf(w, "Time = %lld; Distance = %lld: ", T, D);
        putPath(pathF, nf);
        *w++ = '\n';
    } else {
        w += sprintf(w, "Time = %lld: ", T);
        putPath(pathF, nf);
        *w++ = '\n';
        w += sprintf(w, "Distance = %lld: ", D);
        putPath(pathS, ns);
        *w++ = '\n';
    }
    fwrite(obuf, 1, (size_t)(w - obuf), stdout);
    return 0;
}
