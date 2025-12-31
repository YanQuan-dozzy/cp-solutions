#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXN 1005

static int p[MAXN + 1];
static int head[MAXN + 1], nxt[MAXN * 2], to_[MAXN * 2], eCnt;
static int dist_[MAXN + 1];
static int queue_[MAXN];
static int diam[MAXN + 1];
static char isRoot[MAXN + 1];

static void addEdge(int u, int v) {
    to_[eCnt] = v; nxt[eCnt] = head[u]; head[u] = eCnt++;
    to_[eCnt] = u; nxt[eCnt] = head[v]; head[v] = eCnt++;
}

static int find(int x) {
    while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; }
    return x;
}

static void unite(int a, int b) {
    a = find(a); b = find(b);
    if (a != b) p[a] = b;
}

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    memset(head, -1, sizeof head);
    eCnt = 0;
    for (int i = 0; i <= n; ++i) p[i] = i;

    for (int i = 1; i <= n; ++i) {
        int k;
        scanf("%d", &k);
        for (int j = 0; j < k; ++j) {
            int q;
            scanf("%d", &q);
            addEdge(i, q);
            unite(i, q);
        }
    }

    int circles = 0;
    for (int i = 1; i <= n; ++i) {
        int r = find(i);
        if (!isRoot[r]) { isRoot[r] = 1; ++circles; }
    }

    int answer = 0;
    for (int s = 1; s <= n; ++s) {
        for (int i = 0; i <= n; ++i) dist_[i] = -1;
        dist_[s] = 0;
        int h = 0, t = 0;
        queue_[t++] = s;
        int ecc = 0;
        while (h < t) {
            int u = queue_[h++];
            if (dist_[u] > ecc) ecc = dist_[u];
            for (int i = head[u]; i != -1; i = nxt[i]) {
                int v = to_[i];
                if (dist_[v] < 0) {
                    dist_[v] = dist_[u] + 1;
                    queue_[t++] = v;
                }
            }
        }
        int r = find(s);
        int d = ecc - 1;
        if (d < 0) d = 0;
        if (d > diam[r]) diam[r] = d;
    }
    for (int i = 1; i <= n; ++i)
        if (diam[i] > answer) answer = diam[i];

    printf("%d %d\n", circles, answer);
    return 0;
}
