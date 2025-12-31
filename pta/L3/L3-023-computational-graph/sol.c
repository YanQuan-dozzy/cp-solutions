#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

static int N;
static int *typ, *ia, *ib;
static unsigned char *st;
static double *val, *g;
static char *used;

static char *read_all(void) {
    size_t cap = 1u << 20, len = 0;
    char *buf = (char *)malloc(cap);
    size_t got;
    while ((got = fread(buf + len, 1, cap - len - 1, stdin)) > 0) {
        len += got;
        if (len + 1 >= cap) {
            cap <<= 1;
            buf = (char *)realloc(buf, cap);
        }
    }
    buf[len] = '\0';
    return buf;
}

static int read_int(char **p) {
    char *q = *p;
    while (*q && (*q < '0' || *q > '9')) ++q;
    int v = 0;
    while (*q >= '0' && *q <= '9') { v = v * 10 + (*q - '0'); ++q; }
    *p = q;
    return v;
}

/* 与 C++ 版 putNum 相同的定点输出：llround(x*1000)，四舍五入远离零 */
static void put_num(double x) {
    if (!(fabs(x) < 8e15)) { printf("%.3f", x); return; }
    long long s = llround(x * 1000.0);
    if (s == 0) { fputs("0.000", stdout); return; }
    if (s < 0) { putchar('-'); s = -s; }
    printf("%lld.%03lld", s / 1000, s % 1000);
}

int main(void) {
    char *buf = read_all();
    char *p = buf;

    N = read_int(&p);
    int n = N;

    typ = (int *)malloc(sizeof(int) * (size_t)n);
    ia = (int *)malloc(sizeof(int) * (size_t)n);
    ib = (int *)malloc(sizeof(int) * (size_t)n);
    st = (unsigned char *)calloc((size_t)n, 1);
    val = (double *)calloc((size_t)n, sizeof(double));
    g = (double *)calloc((size_t)n, sizeof(double));
    used = (char *)calloc((size_t)n, 1);

    for (int i = 0; i < n; ++i) {
        int t = read_int(&p);
        typ[i] = t;
        ia[i] = -1;
        ib[i] = -1;
        if (t == 0) {
            val[i] = strtod(p, &p);
        } else if (t <= 3) {
            int x = read_int(&p), y = read_int(&p);
            ia[i] = x;
            ib[i] = y;
            used[x] = 1;
            used[y] = 1;
        } else {
            int x = read_int(&p);
            ia[i] = x;
            used[x] = 1;
        }
    }
    free(buf);

    /* 唯一的输出结点 = 唯一没被引用的结点 */
    int out = 0;
    while (out < n && used[out]) ++out;
    if (out == n) out = n - 1;
    free(used);

    /* 迭代 DFS：后序提交即拓扑序，提交时求值 */
    int *order = (int *)malloc(sizeof(int) * (size_t)n);
    int ocnt = 0;
    int *stack = (int *)malloc(sizeof(int) * (size_t)(2 * n + 2));
    int sp = 0;
    stack[sp++] = out;
    while (sp > 0) {
        int x = stack[--sp];
        if (x >= 0) {
            if (st[x]) continue;
            st[x] = 1;
            stack[sp++] = ~x;
            if (ib[x] >= 0) stack[sp++] = ib[x];
            if (ia[x] >= 0) stack[sp++] = ia[x];
        } else {
            int u = ~x;
            if (st[u] == 2) continue;
            st[u] = 2;
            double x0 = (ia[u] >= 0) ? val[ia[u]] : 0.0;
            switch (typ[u]) {
                case 0: break;
                case 1: val[u] = x0 + val[ib[u]]; break;
                case 2: val[u] = x0 - val[ib[u]]; break;
                case 3: val[u] = x0 * val[ib[u]]; break;
                case 4: val[u] = exp(x0); break;
                case 5: val[u] = log(x0); break;
                default: val[u] = sin(x0); break;
            }
            order[ocnt++] = u;
        }
    }

    /* 反向传播 */
    g[out] = 1.0;
    for (int k = ocnt - 1; k >= 0; --k) {
        int u = order[k];
        double gu = g[u];
        if (gu == 0.0) continue;
        switch (typ[u]) {
            case 1: g[ia[u]] += gu; g[ib[u]] += gu; break;
            case 2: g[ia[u]] += gu; g[ib[u]] -= gu; break;
            case 3: g[ia[u]] += gu * val[ib[u]]; g[ib[u]] += gu * val[ia[u]]; break;
            case 4: g[ia[u]] += gu * val[u]; break;
            case 5: g[ia[u]] += gu / val[ia[u]]; break;
            case 6: g[ia[u]] += gu * cos(val[ia[u]]); break;
            default: break;
        }
    }

    put_num(val[out]);
    putchar('\n');
    int first = 1;
    for (int i = 0; i < n; ++i) {
        if (typ[i] != 0) continue;
        if (!first) putchar(' ');
        first = 0;
        put_num(g[i]);
    }
    putchar('\n');
    return 0;
}
