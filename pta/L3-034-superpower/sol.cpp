// 超能力者大赛 —— 贪心模拟（可读版 / 对照基准）
//
// 规则要点（都是踩过的坑，缺一条就 WA）：
//   1. 时间轴：上一场战斗在第 f 天 -> 第 f+1 天出发 -> 第 f+d 天到达 -> 第 f+1+d 天开打
//   2. Move 行表示"到达"：只要到达日 <= D 就要输出，哪怕第 D+1 天才轮到你出手
//      （第 D+1 天已超出比赛，紧接着就是 Game over）；到达日 > D 才不输出 Move
//   3. 选目标和判负都要排除"刚打完的这座城市"：被城里的强者赶走时不能原地回头
//   4. 判负 = 除刚打完的城市外，别处不存在能力 <= E 的存活团体（不看能否到达）
//   5. 判定顺序：先看时间（决策日 > D 就 Game over），再判负，再选目标
//   6. 能力值先累加，再按累加后的值组联盟（所以 12 号城里 18+8=26 > 20 会立刻反超）
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <map>
#include <algorithm>
using namespace std;
typedef long long ll;

static const ll INF = (ll)4e18;

struct Group {
    int city;
    ll ab;
    bool alive;
};

static vector<Group> g;
static vector<vector<int>> cityGroups;   // 每座城市里（可能死亡的）团体编号
static map<ll, vector<int>> byAbility;   // 能力值 -> 团体编号
static int aliveGroups;                  // 还活着的团体数

// 击败一位对手后：本城所有能力 <= E 的团体立刻合并成一个联盟
// 先只统计（不动状态），确认要合并（>=2 个团体）再清；否则原样保留
static void mergeCity(int c, ll E) {
    vector<int>& v = cityGroups[c];
    vector<int> live;
    live.reserve(v.size());
    for (int id : v) if (g[id].alive) live.push_back(id);
    v.swap(live);

    ll sum = 0;
    int cnt = 0;
    for (int id : v) if (g[id].ab <= E) { sum += g[id].ab; ++cnt; }
    if (cnt <= 1) return;

    for (int id : v) if (g[id].ab <= E) g[id].alive = false;
    vector<int> nv;
    nv.reserve(v.size());
    for (int id : v) if (g[id].alive) nv.push_back(id);

    int nid = (int)g.size();
    g.push_back({c, sum, true});
    nv.push_back(nid);
    v.swap(nv);
    byAbility[sum].push_back(nid);
    aliveGroups -= (cnt - 1);
}

// 城内若恰有一个存活团体，返回它，否则返回 -1
static int onlyGroup(int c) {
    int found = -1;
    for (int id : cityGroups[c]) {
        if (!g[id].alive) continue;
        if (found >= 0) return -1;
        found = id;
    }
    return found;
}

int main() {
    int N, M, Me, D;
    if (scanf("%d %d %d %d", &N, &M, &Me, &D) != 4) return 0;

    g.resize(N);
    cityGroups.assign(M, vector<int>());
    for (int i = 0; i < N; ++i) {
        int c; ll a;
        scanf("%d %lld", &c, &a);
        g[i] = {c, a, true};
        cityGroups[c].push_back(i);
    }

    // ---------- 全源最短路（时间优先，并列时边数最少） ----------
    vector<vector<ll>> dist(M, vector<ll>(M, INF));
    vector<vector<int>> hop(M, vector<int>(M, 0));
    for (int i = 0; i < M; ++i) dist[i][i] = 0;
    for (int e = 0; e < Me; ++e) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);
        if (w < dist[u][v]) {
            dist[u][v] = dist[v][u] = w;
            hop[u][v] = hop[v][u] = 1;
        }
    }
    for (int k = 0; k < M; ++k)
        for (int i = 0; i < M; ++i) {
            if (dist[i][k] >= INF) continue;
            for (int j = 0; j < M; ++j) {
                if (dist[k][j] >= INF) continue;
                ll nd = dist[i][k] + dist[k][j];
                int nh = hop[i][k] + hop[k][j];
                if (nd < dist[i][j] || (nd == dist[i][j] && nh < hop[i][j])) {
                    dist[i][j] = nd;
                    hop[i][j] = nh;
                }
            }
        }

    // ---------- 初始状态 ----------
    ll E = g[0].ab;
    int cur = g[0].city;
    g[0].alive = false;                 // 自己不是目标
    aliveGroups = N - 1;
    for (int i = 1; i < N; ++i) byAbility[g[i].ab].push_back(i);

    if (aliveGroups == 0) { printf("WIN on day 1 with %lld!\n", E); return 0; }

    int lst = -1;             // 上一场战斗所在的城市：选目标、判负都排除它
    ll f = 0;                 // 上一场战斗结束的那一天

    for (;;) {
        ll day = f + 1;                                   // 本轮决策日 / 出征日
        if (day > D) { printf("Game over with %lld.\n", E); return 0; }

        // ---- 判负：除刚打完的城市外，别处还有没有能力 <= E 的存活团体 ----
        bool any = false;
        {
            auto it = byAbility.upper_bound(E);
            while (it != byAbility.begin() && !any) {
                --it;
                for (int id : it->second)
                    if (g[id].alive && g[id].city != lst) { any = true; break; }
            }
        }
        if (!any) { printf("Lose on day %lld with %lld.\n", day, E); return 0; }

        // ---- 第 1 步：能力最接近(<=E) -> 最近 -> 途径城市最少 -> 城市编号最小 ----
        // 排除刚打完的城市；不可达的城市不参与
        int tgt = -1;
        ll tgtD = INF;
        {
            auto it = byAbility.upper_bound(E);
            while (it != byAbility.begin() && tgt < 0) {
                --it;
                int bb = -1; ll bd = INF; int bh = 0, bc = 0;
                for (int id : it->second) {
                    if (!g[id].alive) continue;
                    int c = g[id].city;
                    if (c == lst || dist[cur][c] >= INF) continue;
                    ll d = dist[cur][c]; int h = hop[cur][c];
                    if (bb < 0 || d < bd || (d == bd && (h < bh || (h == bh && c < bc)))) {
                        bb = id; bd = d; bh = h; bc = c;
                    }
                }
                if (bb >= 0) { tgt = bb; tgtD = bd; }
            }
        }
        if (tgt < 0) { printf("Game over with %lld.\n", E); return 0; }

        ll fightDay = day + tgtD;                         // 出征日 + 路程
        if (fightDay > D + 1) { printf("Game over with %lld.\n", E); return 0; }  // 路都走不完
        if (tgtD > 0) printf("Move from %d to %d.\n", cur, g[tgt].city);
        cur = g[tgt].city;
        if (fightDay > D) { printf("Game over with %lld.\n", E); return 0; }      // 到了，但已不能出手

        // ---- 开打 ----
        lst = cur;
        E += g[tgt].ab;
        printf("Get %lld at %d on day %lld.\n", g[tgt].ab, cur, fightDay);
        g[tgt].alive = false; --aliveGroups;
        f = fightDay;
        if (aliveGroups == 0) { printf("WIN on day %lld with %lld!\n", f, E); return 0; }
        mergeCity(cur, E);

        // ---- 第 2 步：次日若本城只剩这一个团且打得过，再打一场 ----
        ll nd = f + 1;
        if (nd > D) { printf("Game over with %lld.\n", E); return 0; }
        int only = onlyGroup(cur);
        if (only >= 0 && g[only].ab <= E) {
            E += g[only].ab;
            printf("Get %lld at %d on day %lld.\n", g[only].ab, cur, nd);
            g[only].alive = false; --aliveGroups;
            f = nd;
            if (aliveGroups == 0) { printf("WIN on day %lld with %lld!\n", f, E); return 0; }
        }
    }
}
