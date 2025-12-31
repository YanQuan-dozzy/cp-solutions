#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 1028: DFS 枚举 起点->ROM 简单路径并标记路径点，再查起点可达点是否都被标记 */

static int V;
static int adjHead[32], adjTo[1024], adjNxt[1024], adjCnt;
static char canRom[32], reach_[32], onPath[32];
static long long ways = 0;
static int sId, romId;
static int path[32], plen;

static void addEdge(int u, int v) {
    adjTo[adjCnt] = v; adjNxt[adjCnt] = adjHead[u]; adjHead[u] = adjCnt++;
    adjTo[adjCnt] = u; adjNxt[adjCnt] = adjHead[v]; adjHead[v] = adjCnt++;
}

static void dfs(int u, unsigned vis) {
    for (int i = adjHead[u]; i != -1; i = adjNxt[i]) {
        int v = adjTo[i];
        if (vis >> v & 1) continue;
        if (!canRom[v]) continue;
        if (v == romId) {
            ++ways;
            for (int j = 0; j < plen; ++j) onPath[path[j]] = 1;
            onPath[romId] = 1;
            continue;
        }
        path[plen++] = v;
        dfs(v, vis | (1u << v));
        --plen;
    }
}

static int q[32];

int main(void) {
    int n, K;
    if (scanf("%d %d", &n, &K) != 2) return 0;
    char sbuf[8];
    scanf("%s", sbuf);

    static char ea[105][8], eb[105][8];
    static char names[40][8];
    int nameN = 0;
    strcpy(names[nameN++], sbuf);
    for (int i = 0; i < K; ++i) {
        scanf("%s %s", ea[i], eb[i]);
        int fa = 1, fb = 1;
        for (int j = 0; j < nameN; ++j) {
            if (!strcmp(names[j], ea[i])) fa = 0;
            if (!strcmp(names[j], eb[i])) fb = 0;
        }
        if (fa) strcpy(names[nameN++], ea[i]);
        if (fb) strcpy(names[nameN++], eb[i]);
    }
    int hasRom = 0;
    for (int j = 0; j < nameN; ++j)
        if (!strcmp(names[j], "ROM")) hasRom = 1;
    if (!hasRom) strcpy(names[nameN++], "ROM");

    /* 排序名字，二分查 id */
    for (int x = 1; x < nameN; ++x) {
        char tmp[8];
        strcpy(tmp, names[x]);
        int y = x - 1;
        while (y >= 0 && strcmp(names[y], tmp) > 0) { strcpy(names[y + 1], names[y]); --y; }
        strcpy(names[y + 1], tmp);
    }
    V = nameN;
    memset(adjHead, -1, sizeof adjHead);
    adjCnt = 0;
    for (int i = 0; i < K; ++i) {
        int a = -1, b = -1;
        for (int j = 0; j < V; ++j) {
            if (!strcmp(names[j], ea[i])) a = j;
            if (!strcmp(names[j], eb[i])) b = j;
        }
        addEdge(a, b);
    }
    sId = -1; romId = -1;
    for (int j = 0; j < V; ++j) {
        if (!strcmp(names[j], sbuf)) sId = j;
        if (!strcmp(names[j], "ROM")) romId = j;
    }

    memset(canRom, 0, sizeof canRom);
    canRom[romId] = 1;
    {
        int h = 0, t = 0;
        q[t++] = romId;
        while (h < t) {
            int u = q[h++];
            for (int i = adjHead[u]; i != -1; i = adjNxt[i])
                if (!canRom[adjTo[i]]) { canRom[adjTo[i]] = 1; q[t++] = adjTo[i]; }
        }
    }
    memset(reach_, 0, sizeof reach_);
    reach_[sId] = 1;
    {
        int h = 0, t = 0;
        q[t++] = sId;
        while (h < t) {
            int u = q[h++];
            if (u == romId) continue;
            for (int i = adjHead[u]; i != -1; i = adjNxt[i])
                if (!reach_[adjTo[i]]) { reach_[adjTo[i]] = 1; q[t++] = adjTo[i]; }
        }
    }

    memset(onPath, 0, sizeof onPath);
    plen = 0;
    if (canRom[sId]) {
        path[plen++] = sId;
        dfs(sId, 1u << sId);
        --plen;
    }

    int ok = 1;
    for (int v = 0; v < V; ++v)
        if (reach_[v] && !onPath[v]) { ok = 0; break; }

    printf("%s\n%lld\n", ok ? "Yes" : "No", ways);
    return 0;
}
