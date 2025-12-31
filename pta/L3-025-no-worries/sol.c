#include <stdio.h>
#include <stdlib.h>

static char *buf;
static size_t blen, bpos;

static int read_int(void) {
    while (bpos < blen && (buf[bpos] < '0' || buf[bpos] > '9')) ++bpos;
    if (bpos >= blen) return -1;
    int x = 0;
    while (bpos < blen && buf[bpos] >= '0' && buf[bpos] <= '9') {
        x = x * 10 + (buf[bpos] - '0');
        ++bpos;
    }
    return x;
}

int main(void) {
    size_t cap = 1u << 20, len = 0, got;
    buf = (char *)malloc(cap);
    while ((got = fread(buf + len, 1, cap - len - 1, stdin)) > 0) {
        len += got;
        if (len + 1 >= cap) {
            cap <<= 1;
            buf = (char *)realloc(buf, cap);
        }
    }
    buf[len] = '\0';
    blen = len;
    bpos = 0;

    int n = read_int();
    int m = read_int();
    if (n <= 0) return 0;

    int *eu = (int *)malloc(sizeof(int) * (size_t)(m > 0 ? m : 1));
    int *ev = (int *)malloc(sizeof(int) * (size_t)(m > 0 ? m : 1));
    int *deg = (int *)calloc((size_t)n + 2, sizeof(int));

    for (int i = 0; i < m; ++i) {
        eu[i] = read_int();
        ev[i] = read_int();
        ++deg[eu[i]];
    }

    int *head = (int *)calloc((size_t)n + 2, sizeof(int));
    for (int u = 1; u <= n; ++u) head[u + 1] = head[u] + deg[u];
    int *adj = (int *)malloc(sizeof(int) * (size_t)(m > 0 ? m : 1));
    int *cur = (int *)malloc(sizeof(int) * (size_t)(n + 2) * sizeof(int));
    for (int i = 0; i <= n + 1; ++i) cur[i] = head[i];
    for (int i = 0; i < m; ++i) adj[cur[eu[i]]++] = ev[i];

    int A = read_int(), B = read_int();

    if (A == B) {
        puts("1 Yes");
        return 0;
    }

    int *f = (int *)calloc((size_t)n + 1, sizeof(int));
    char *canB = (char *)calloc((size_t)n + 1, 1);
    char *vis = (char *)calloc((size_t)n + 1, 1);
    int *st = (int *)malloc(sizeof(int) * (size_t)(2 * n + 2));
    int sp = 0;

    f[B] = 1;
    canB[B] = 1;
    vis[B] = 1;

    int ok = 1;
    st[sp++] = A;
    vis[A] = 1;

    while (sp > 0) {
        int u = st[sp - 1];
        if (u > 0) {
            st[sp - 1] = -u;
            for (int i = head[u], e = head[u + 1]; i < e; ++i) {
                int v = adj[i];
                if (!vis[v]) { vis[v] = 1; st[sp++] = v; }
            }
        } else {
            u = -u;
            sp--;
            int s = 0;
            char c = 0;
            for (int i = head[u], e = head[u + 1]; i < e; ++i) {
                int v = adj[i];
                s += f[v];
                c |= canB[v];
            }
            f[u] = s;
            canB[u] = c;
            if (!c) ok = 0;
        }
    }

    printf("%d %s\n", f[A], ok ? "Yes" : "No");
    return 0;
}
