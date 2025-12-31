// L3-011 直捣黄龙 —— 深度优化版
//
// 算法与 sol.cpp 完全一致：Dijkstra 维护 (距离, 路径条数, 城镇数, 歼敌数, 前驱)，
// 距离相同则累加条数并按"城镇更多→歼敌更多"换前驱，堆仍用 pair<ll,int>+greater，
// 编号仍按"首次出现顺序"分配（起点 → N-1 个城镇 → 终点 → 各边端点），
// 保证并列时的取舍与基线逐位相同。
// 工程改动：
//   1) fread 全量缓冲 + 手写整数/城市名扫描，替换 cin >> string（每字符穿过同步流）；
//   2) unordered_map<string,int> 换成 26^3 直接寻址表（0..17575），无哈希、无分配；
//   3) 邻接表定长分配（CSR），输出拼进栈缓冲一次 fwrite。
#include <bits/stdc++.h>
using namespace std;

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

// 读一个城市名，压成 0..17575 的键（题目保证 3 个大写字母）
inline int nextName() {
    while (ip < iend && (unsigned char)*ip <= ' ') ++ip;
    if (ip >= iend && !refill()) return -1;
    int key = 0, cnt = 0;
    while (cnt < 3) {
        if (ip >= iend && !refill()) break;
        char c = *ip;
        if ((unsigned char)c <= ' ') break;
        key = key * 26 + (c - 'A');
        ++ip;
        ++cnt;
    }
    return key;
}

}  // namespace io

// 城市名是 26^3 空间里的三元组，地址表直接开到 26^3
enum { MAXC = 26 * 26 * 26 };

static int idOf[MAXC];
static char names[MAXC][4];
static int enemy[MAXC];
static int deg[MAXC], head[MAXC + 1], curPos[MAXC];
static long long dist[MAXC];
static int ways[MAXC], towns[MAXC], kill_[MAXC], pre[MAXC], path_[MAXC];

int main() {
    int N = io::nextInt(), K = io::nextInt();
    if (N <= 0) return 0;
    int keyStart = io::nextName(), keyTarget = io::nextName();

    memset(idOf, 0xff, sizeof idOf);
    int nameCnt = 0;

    auto getId = [&](int key) -> int {
        int& slot = idOf[key];
        if (slot >= 0) return slot;
        slot = nameCnt;
        int v = key;
        names[nameCnt][0] = (char)('A' + v / 676);
        names[nameCnt][1] = (char)('A' + (v / 26) % 26);
        names[nameCnt][2] = (char)('A' + v % 26);
        names[nameCnt][3] = 0;
        return nameCnt++;
    };

    int s = getId(keyStart);
    for (int i = 0; i < N - 1; ++i) {
        int key = io::nextName();
        int e = io::nextInt();
        enemy[getId(key)] = e;
    }
    int t = getId(keyTarget);

    // 先按"首次出现"顺序给边上的城市编号，再建定长 CSR 邻接表
    vector<int> eu(K), ev(K), ew(K);
    for (int i = 0; i < K; ++i) {
        eu[i] = getId(io::nextName());
        ev[i] = getId(io::nextName());
        ew[i] = io::nextInt();
    }

    int n = nameCnt;
    for (int i = 0; i < K; ++i) { ++deg[eu[i]]; ++deg[ev[i]]; }
    head[0] = 0;
    for (int i = 0; i < n; ++i) head[i + 1] = head[i] + deg[i];
    memcpy(curPos, head, sizeof(int) * (size_t)n);
    vector<int> eto(2 * (size_t)K), ew2(2 * (size_t)K);
    for (int i = 0; i < K; ++i) {
        int p = curPos[eu[i]]++;
        eto[p] = ev[i]; ew2[p] = ew[i];
        p = curPos[ev[i]]++;
        eto[p] = eu[i]; ew2[p] = ew[i];
    }

    const long long INF = (long long)4e18;
    for (int i = 0; i < n; ++i) { dist[i] = INF; ways[i] = 0; towns[i] = 0; kill_[i] = 0; pre[i] = -1; }

    priority_queue<pair<long long, int>, vector<pair<long long, int>>,
                   greater<pair<long long, int>>> pq;

    dist[s] = 0;
    ways[s] = 1;
    pq.push(make_pair(0, s));

    while (!pq.empty()) {
        pair<long long, int> top = pq.top();
        pq.pop();
        long long d = top.first;
        int u = top.second;
        if (d != dist[u]) continue;

        for (int i = head[u]; i < head[u + 1]; ++i) {
            int v = eto[i];
            long long nd = d + ew2[i];
            if (nd < dist[v]) {
                dist[v] = nd;
                ways[v] = ways[u];
                towns[v] = towns[u] + 1;
                kill_[v] = kill_[u] + enemy[v];
                pre[v] = u;
                pq.push(make_pair(nd, v));
            } else if (nd == dist[v]) {
                ways[v] += ways[u];
                int nt = towns[u] + 1;
                int nk = kill_[u] + enemy[v];
                if (nt > towns[v] || (nt == towns[v] && nk > kill_[v])) {
                    towns[v] = nt;
                    kill_[v] = nk;
                    pre[v] = u;
                }
            }
        }
    }

    int plen = 0;
    for (int cur = t; cur != -1; cur = pre[cur]) path_[plen++] = cur;

    static char obuf[1 << 17];
    char* w = obuf;
    for (int i = plen - 1; i >= 0; --i) {
        if (i != plen - 1) { *w++ = '-'; *w++ = '>'; }
        const char* nm = names[path_[i]];
        *w++ = nm[0]; *w++ = nm[1]; *w++ = nm[2];
    }
    *w++ = '\n';
    w += sprintf(w, "%d %lld %d\n", ways[t], dist[t], kill_[t]);
    fwrite(obuf, 1, (size_t)(w - obuf), stdout);
    return 0;
}
