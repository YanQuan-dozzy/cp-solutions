#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAXN 105
#define MAXH 1200000

static double g[MAXN][MAXN];
static double dist[MAXN][MAXN];
static int N, M, x1_, y1_, x2_, y2_;

typedef struct { double d; int v; } HNode;
static HNode heap[MAXH];
static int hn;

static void hpush(double d, int v) {
    int i = hn++;
    heap[i].d = d;
    heap[i].v = v;
    while (i > 0) {
        int p = (i - 1) >> 1;
        if (heap[p].d <= heap[i].d) break;
        HNode t = heap[p];
        heap[p] = heap[i];
        heap[i] = t;
        i = p;
    }
}

static HNode hpop(void) {
    HNode top = heap[0];
    heap[0] = heap[--hn];
    int i = 0;
    for (;;) {
        int l = 2 * i + 1, r = l + 1, s = i;
        if (l < hn && heap[l].d < heap[s].d) s = l;
        if (r < hn && heap[r].d < heap[s].d) s = r;
        if (s == i) break;
        HNode t = heap[s];
        heap[s] = heap[i];
        heap[i] = t;
        i = s;
    }
    return top;
}

static long long cross(int x, int y) {
    long long vx = x2_ - x1_, vy = y2_ - y1_;
    long long wx = x - x1_, wy = y - y1_;
    return vx * wy - vy * wx;
}

static const int dx[8] = {1, -1, 0, 0, 1, 1, -1, -1};
static const int dy[8] = {0, 0, 1, -1, 1, -1, 1, -1};

static double dijkstra(int side) {
    const double SQRT2M1 = sqrt(2.0) - 1.0;
    const double INF = 1e100;
    for (int y = 0; y < N; ++y)
        for (int x = 0; x < M; ++x)
            dist[y][x] = INF;

    hn = 0;
    dist[y1_][x1_] = g[y1_][x1_];
    hpush(dist[y1_][x1_], y1_ * M + x1_);

    while (hn > 0) {
        HNode cur = hpop();
        int x = cur.v % M, y = cur.v / M;
        if (cur.d != dist[y][x]) continue;

        for (int k = 0; k < 8; ++k) {
            int nx = x + dx[k], ny = y + dy[k];
            if (nx < 0 || nx >= M || ny < 0 || ny >= N) continue;

            int isEnd = (nx == x2_ && ny == y2_);
            if (!isEnd) {
                long long cr = cross(nx, ny);
                if (cr == 0) continue;
                if ((side == 1 && cr < 0) || (side == -1 && cr > 0)) continue;
            }

            double nd = cur.d + g[ny][nx];
            if (k >= 4) nd += (g[y][x] + g[ny][nx]) * SQRT2M1;

            if (nd < dist[ny][nx]) {
                dist[ny][nx] = nd;
                hpush(nd, ny * M + nx);
            }
        }
    }
    return dist[y2_][x2_];
}

int main(void) {
    if (scanf("%d %d", &N, &M) != 2) return 0;
    for (int y = 0; y < N; ++y)
        for (int x = 0; x < M; ++x) {
            double v;
            if (scanf("%lf", &v) != 1) return 0;
            g[y][x] = v;
        }
    scanf("%d %d %d %d", &x1_, &y1_, &x2_, &y2_);

    double ans = dijkstra(1) + dijkstra(-1) - g[y1_][x1_] - g[y2_][x2_];
    printf("%.2f\n", ans);
    return 0;
}
