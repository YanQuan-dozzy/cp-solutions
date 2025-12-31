#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define NSYM 18278
#define KBASE 18278u

static int tab[NSYM];
static const uint32_t *g_keyOf;

static int cmp_order(const void *a, const void *b)
{
    uint32_t ka = g_keyOf[*(const int *)a], kb = g_keyOf[*(const int *)b];
    return ka < kb ? -1 : (ka > kb ? 1 : 0);
}

static int cmp_u32(const void *a, const void *b)
{
    uint32_t x = *(const uint32_t *)a, y = *(const uint32_t *)b;
    return x < y ? -1 : (x > y ? 1 : 0);
}

int main(void)
{
    size_t cap = 1u << 22, len = 0;
    char *in = (char *)malloc(cap);
    if (!in) return 1;
    for (;;) {
        if (len == cap) {
            cap <<= 1;
            char *t = (char *)realloc(in, cap);
            if (!t) return 1;
            in = t;
        }
        size_t r = fread(in + len, 1, cap - len, stdin);
        if (!r) break;
        len += r;
    }
    {
        char *t = (char *)realloc(in, len + 1);
        if (!t) return 1;
        in = t;
    }
    in[len] = '\0';
    const char *p = in;
    while (*p == ' ' || *p == '\n' || *p == '\r' || *p == '\t') ++p;
    int n = 0;
    while (*p >= '0' && *p <= '9') n = n * 10 + (*p++ - '0');

    memset(tab, -1, sizeof(tab));
    int m = 0;
    size_t keyCap = (size_t)n * 10 + 16;
    uint32_t *keyOf = (uint32_t *)malloc(keyCap * sizeof(uint32_t));
    size_t edgeCap = (size_t)n + 16, edgeCount = 0;
    uint32_t *edges = (uint32_t *)malloc(edgeCap * sizeof(uint32_t));
    if (!keyOf || !edges) return 1;

    int prev[16], cur[16], pc = 0;

    for (int i = 0; i < n; i++) {
        int cc = 0;
        while (*p == ' ' || *p == '\n' || *p == '\r' || *p == '\t') ++p;
        for (;;) {
            uint32_t key = 0;
            int l = 0;
            while (*p >= 'a' && *p <= 'z') {
                if (l < 3) key |= (uint32_t)(unsigned char)(*p) << (16 - 8 * l);
                ++l; ++p;
            }
            if (l > 3) l = 3;
            int v = (int)(key >> 16) - 'a';
            if (l >= 2) v = v * 26 + (int)((key >> 8) & 0xFF) - 'a';
            if (l >= 3) v = v * 26 + (int)(key & 0xFF) - 'a';
            int idx = (l == 1 ? 0 : (l == 2 ? 26 : 702)) + v;

            int id = tab[idx];
            if (id < 0) {
                id = tab[idx] = m++;
                if ((size_t)m > keyCap) {
                    keyCap = keyCap * 2 + 16;
                    uint32_t *t = (uint32_t *)realloc(keyOf, keyCap * sizeof(uint32_t));
                    if (!t) return 1;
                    keyOf = t;
                }
                keyOf[id] = key;
            }
            if (cc < 16) cur[cc] = id;
            cc++;
            if (*p == '.') { ++p; continue; }
            break;
        }
        if (cc > 16) cc = 16;
        if (i > 0 && cc == pc) {
            for (int j = 0; j < cc; j++)
                if (prev[j] != cur[j]) {
                    if (edgeCount == edgeCap) {
                        edgeCap = edgeCap * 2 + 16;
                        uint32_t *t = (uint32_t *)realloc(edges, edgeCap * sizeof(uint32_t));
                        if (!t) return 1;
                        edges = t;
                    }
                    edges[edgeCount++] = (uint32_t)prev[j] * KBASE + (uint32_t)cur[j];
                    break;
                }
        }
        memcpy(prev, cur, sizeof(int) * (size_t)cc);
        pc = cc;
    }

    qsort(edges, edgeCount, sizeof(uint32_t), cmp_u32);
    {
        size_t w = 0;
        for (size_t r = 0; r < edgeCount; r++)
            if (w == 0 || edges[r] != edges[w - 1]) edges[w++] = edges[r];
        edgeCount = w;
    }

    int *order = (int *)malloc((size_t)m * sizeof(int));
    int *rankOf = (int *)malloc((size_t)m * sizeof(int));
    if (!order || !rankOf) return 1;
    for (int i = 0; i < m; i++) order[i] = i;
    g_keyOf = keyOf;
    qsort(order, (size_t)m, sizeof(int), cmp_order);
    for (int r = 0; r < m; r++) rankOf[order[r]] = r;

    for (size_t r = 0; r < edgeCount; r++) {
        uint32_t u = edges[r] / KBASE, v = edges[r] % KBASE;
        edges[r] = (uint32_t)rankOf[u] * KBASE + (uint32_t)rankOf[v];
    }
    qsort(edges, edgeCount, sizeof(uint32_t), cmp_u32);
    {
        size_t w = 0;
        for (size_t r = 0; r < edgeCount; r++)
            if (w == 0 || edges[r] != edges[w - 1]) edges[w++] = edges[r];
        edgeCount = w;
    }

    int *start = (int *)calloc((size_t)m + 1, sizeof(int));
    int *adj = (int *)malloc((edgeCount ? edgeCount : 1) * sizeof(int));
    int *indeg = (int *)calloc((size_t)m, sizeof(int));
    int *pos = (int *)malloc((size_t)m * sizeof(int));
    if (!start || !adj || !indeg || !pos) return 1;

    for (size_t r = 0; r < edgeCount; r++) start[(int)(edges[r] / KBASE) + 1]++;
    for (int i = 0; i < m; i++) start[i + 1] += start[i];
    memcpy(pos, start, (size_t)m * sizeof(int));
    for (size_t r = 0; r < edgeCount; r++) {
        int u = (int)(edges[r] / KBASE), v = (int)(edges[r] % KBASE);
        adj[pos[u]++] = v;
        indeg[v]++;
    }

    int *heap = (int *)malloc((size_t)m * sizeof(int));
    int *ans = (int *)malloc((size_t)m * sizeof(int));
    if (!heap || !ans) return 1;
    int hn = 0;
    for (int i = 0; i < m; i++)
        if (!indeg[i]) {
            int k = hn++;
            heap[k] = i;
            while (k > 0) {
                int par = (k - 1) >> 1;
                if (heap[par] <= heap[k]) break;
                int tmp = heap[par]; heap[par] = heap[k]; heap[k] = tmp;
                k = par;
            }
        }
    int an = 0;
    while (hn > 0) {
        int u = heap[0];
        heap[0] = heap[--hn];
        {
            int k = 0;
            for (;;) {
                int l = 2 * k + 1, r = l + 1, sm = k;
                if (l < hn && heap[l] < heap[sm]) sm = l;
                if (r < hn && heap[r] < heap[sm]) sm = r;
                if (sm == k) break;
                int tmp = heap[sm]; heap[sm] = heap[k]; heap[k] = tmp;
                k = sm;
            }
        }
        ans[an++] = u;
        for (int k = start[u]; k < start[u + 1]; k++) {
            int v = adj[k];
            if (--indeg[v] == 0) {
                int t = hn++;
                heap[t] = v;
                while (t > 0) {
                    int par = (t - 1) >> 1;
                    if (heap[par] <= heap[t]) break;
                    int tmp = heap[par]; heap[par] = heap[t]; heap[t] = tmp;
                    t = par;
                }
            }
        }
    }

    size_t ocap = (size_t)m * 4 + 16, olen = 0;
    char *ob = (char *)malloc(ocap);
    if (!ob) return 1;
    for (int i = 0; i < an; i++) {
        if (i) ob[olen++] = '.';
        uint32_t key = keyOf[order[ans[i]]];
        ob[olen++] = (char)(key >> 16);
        if (key & 0xFF00) ob[olen++] = (char)((key >> 8) & 0xFF);
        if (key & 0x00FF) ob[olen++] = (char)(key & 0xFF);
    }
    ob[olen++] = '\n';
    fwrite(ob, 1, olen, stdout);
    return 0;
}
