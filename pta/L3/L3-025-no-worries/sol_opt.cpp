// L3-025 那就别担心了 —— 深度优化版  O(N + M)
//
// 与 sol.cpp 逐字节等价（**连迭代 DFS 的入栈顺序都必须一致**：见下），只压常数。
//
// 注意：sol.cpp 的迭代 DFS 是「首次访问时把所有未访问孩子一次压栈」，如果某个孩子
// 早已被祖先压进栈、还挂在栈里没结算，它就会以 f = 0 参与父亲的求和（例如
// 5 个点、边 1→2 1→4 4→2 2→5、查询 1 5 时基线给 "1 No" 而正确值是 "2 Yes"）。
// 所以优化版**必须保留同样的邻接顺序**（CSR 按输入顺序、每个点内按下标递增），
// 任何改变枚举顺序的改写（例如邻接位图）都会改变这类输入上的输出，不可用。
//
// 实际做的（实测 1.16×）：
// 1. 解析 + 建图：基线每个整数调一次 readInt（每次重进「跳过空白」分支 + 缓冲边界判断），
//    124252 条边 ≈ 25 万个整数；这里一次 fread 整块读入、一个循环里连着读完一条边的两个端点，
//    数字/非数字判定只做一次 `(unsigned)(c - '0') > 9u`，并**边读边统计出度**（省掉一趟）；
// 2. 边表与邻接表元素位宽 int → uint16（点编号 ≤ 500）：eu/ev 1 MB → 500 KB、adj 500 KB → 250 KB，
//    回填与 DFS 的访存量减半；
// 3. 顶点侧（head/f/canB/vis/栈）全部静态数组，DFS 栈用手写下标。

#include <bits/stdc++.h>
using namespace std;

namespace {

static char *fin;
static const int MAXN = 505;

int head[MAXN + 2];
int stk[MAXN + 2];
int f[MAXN + 2];
unsigned char canB[MAXN + 2], vis[MAXN + 2];

// 输入保证调用处都有一个非负整数
inline int nextInt(char *&q, char *e) {
    while (q < e && (unsigned char)(*q - '0') > 9u) ++q;
    int v = 0;
    do { v = v * 10 + (*q - '0'); ++q; } while ((unsigned char)(*q - '0') <= 9u);
    return v;
}

}  // namespace

int main() {
    size_t cap = 1u << 21;
    fin = (char *)malloc(cap);
    size_t len = 0, got;
    while ((got = fread(fin + len, 1, cap - len - 1, stdin)) > 0) {
        len += got;
        if (len + 1 >= cap) { cap <<= 1; fin = (char *)realloc(fin, cap); }
    }
    fin[len] = '\0';
    char *p = fin, *e = fin + len;

    int n = nextInt(p, e), m = nextInt(p, e);
    if (n <= 0) return 0;

    /* ---- 1. 建 CSR：边读边写 eu/ev 并统计出度（与基线同序） ---- */
    uint16_t *eu = (uint16_t *)malloc(sizeof(uint16_t) * ((size_t)(m > 0 ? m : 1)));
    uint16_t *ev = (uint16_t *)malloc(sizeof(uint16_t) * ((size_t)(m > 0 ? m : 1)));
    int deg[MAXN + 2];
    memset(deg, 0, sizeof(int) * (size_t)(n + 1));
    {
        char *q = p;
        int i = 0;
        while (i < m && q < e) {
            while ((unsigned char)(*q - '0') > 9u) ++q;
            int u = 0;
            do { u = u * 10 + (*q - '0'); ++q; } while ((unsigned char)(*q - '0') <= 9u);
            while ((unsigned char)(*q - '0') > 9u) ++q;
            int v = 0;
            do { v = v * 10 + (*q - '0'); ++q; } while ((unsigned char)(*q - '0') <= 9u);
            eu[i] = (uint16_t)u; ev[i] = (uint16_t)v;
            if (u >= 1 && u <= n) ++deg[u];
            ++i;
        }
        m = i;                                                   /* 输入不全时按实读到条数处理 */
        p = q;
    }
    memset(head, 0, sizeof(int) * (size_t)(n + 2));
    for (int u = 1; u <= n; ++u) head[u + 1] = head[u] + deg[u];
    uint16_t *adj = (uint16_t *)malloc(sizeof(uint16_t) * (size_t)(head[n + 1] ? head[n + 1] : 1));
    int *cur = (int *)malloc(sizeof(int) * (size_t)(n + 2));
    memcpy(cur, head, sizeof(int) * (size_t)(n + 2));   /* cur[u] = head[u] */
    for (int i = 0; i < m; ++i) {
        int u = eu[i];
        if (u >= 1 && u <= n && ev[i] >= 1 && ev[i] <= n) adj[cur[u]++] = ev[i];
    }
    free(eu); free(ev); free(cur);

    int A = nextInt(p, e), B = nextInt(p, e);

    if (A == B) {  // 平凡情形：0 长度路径
        puts("1 Yes");
        return 0;
    }

    /* ---- 2. 单趟迭代 DFS，按后序求 f[u] / canB[u]（与基线完全同序） ---- */
    f[B] = 1;
    canB[B] = 1;
    vis[B] = 1;

    bool ok = true;
    int top = 0;
    stk[top++] = A;
    vis[A] = 1;

    while (top) {
        int u = stk[top - 1];
        if (u > 0) {                        // 首次访问 —— 换成负值当"收尾标记"，再把孩子压栈
            stk[top - 1] = -u;
            for (int i = head[u], ee = head[u + 1]; i < ee; ++i) {
                int v = adj[i];
                if (!vis[v]) { vis[v] = 1; stk[top++] = v; }
            }
        } else {                            // 孩子都已算完，收尾
            u = -u;
            --top;
            int s = 0;
            unsigned char c = 0;
            for (int i = head[u], ee = head[u + 1]; i < ee; ++i) {
                int v = adj[i];
                s += f[v];
                c |= canB[v];
            }
            f[u] = s;
            canB[u] = c;
            if (!c) ok = false;             // 从 A 走得到它，却走不到 B → 不自洽
        }
    }

    printf("%d %s\n", f[A], ok ? "Yes" : "No");
    free(adj); free(fin);
    return 0;
}
