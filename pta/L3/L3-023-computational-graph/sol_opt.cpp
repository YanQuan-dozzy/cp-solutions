// L3-023 计算图 —— 深度优化版  O(N)
//
// 与 sol.cpp 逐字节等价的前提：值的运算顺序完全不变（同一个 parseDouble、
// 同样的 +/-/×/exp/log/sin 调用次序），只改「怎么走到」：
//
// 1. 计算图的输入按行给出，孩子的编号几乎总是比自己小（sample 与 PTA 数据都是），
//    这时后序 = 下标逆序，于是
//      * 正向值传播可以按下标顺序单趟扫（顺序访存，不再 DFS 随机跳）；
//      * 反向梯度按下标逆序单趟扫；
//    解析时顺便校验「孩子编号 < 自己」，一旦不成立就退回 sol.cpp 的显式栈 DFS，
//    保证任意输入下都与基线一致。
// 2. 结点结构 16 B → 12 B（int a,b + unsigned char t,st），静态数组替代 vector，
//    栈指针手写（去掉 vector 的容量检查）。
// 3. 解析：读整数只做一次字符类判断（`(unsigned)(c-'0') > 9`），不再每字符两次比较。

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>

namespace {

const int MAXN = 50000 + 8;

struct Node {
    int a, b;                 // 孩子下标，-1 表示没有
    unsigned char t, st;      // 类型 / DFS 状态
};

Node nd[MAXN];
double val[MAXN], g[MAXN];
unsigned char used[MAXN];
int stk[MAXN * 4];            // DFS 回退路径用的显式栈（深度 ≤ 2n+1）
int orderArr[MAXN];

// 快速十进制解析：数字总长 ≤ 15 位时 (double)N / 10^k 为一次正确舍入的除法，
// 与 strtod 逐位相同；指数形式或超长数字回退 strtod。（与 sol.cpp 完全一致）
inline double parseDouble(char *&p) {
    static const double PW[16] = {1e0, 1e1, 1e2, 1e3, 1e4, 1e5, 1e6, 1e7,
                                  1e8, 1e9, 1e10, 1e11, 1e12, 1e13, 1e14, 1e15};
    char *q = p;
    while (*q == ' ' || *q == '\n' || *q == '\r' || *q == '\t') ++q;
    bool neg = false;
    if (*q == '-') { neg = true; ++q; }
    else if (*q == '+') { ++q; }
    unsigned long long N = 0;
    int digits = 0, fd = 0;
    bool any = false;
    while (*q >= '0' && *q <= '9') { N = N * 10 + (unsigned)(*q - '0'); ++q; ++digits; any = true; }
    if (*q == '.') {
        ++q;
        while (*q >= '0' && *q <= '9') { N = N * 10 + (unsigned)(*q - '0'); ++q; ++digits; ++fd; any = true; }
    }
    if (!any || digits > 15 || fd > 15 || *q == 'e' || *q == 'E')
        return strtod(p, &p);
    p = q;
    double v = (double)N / PW[fd];
    return neg ? -v : v;
}

// 读整数（输入保证每次调用前都有一个合法整数）
inline int readInt(char *&p) {
    char c = *p;
    while ((unsigned char)(c - '0') > 9u) { if (!c) return 0; c = *++p; }
    int v = 0;
    do { v = v * 10 + (c - '0'); c = *++p; } while ((unsigned char)(c - '0') <= 9u);
    return v;
}

inline void gradPush(int u) {  // 反向传播一个结点（与基线的 switch 一一对应）
    double gu = g[u];
    if (gu == 0.0) return;
    const Node &q = nd[u];
    switch (q.t) {
        case 1: g[q.a] += gu;            g[q.b] += gu;            break;
        case 2: g[q.a] += gu;            g[q.b] -= gu;            break;
        case 3: g[q.a] += gu * val[q.b]; g[q.b] += gu * val[q.a]; break;
        case 4: g[q.a] += gu * val[u];                            break;
        case 5: g[q.a] += gu / val[q.a];                          break;
        case 6: g[q.a] += gu * cos(val[q.a]);                     break;
        default: break;
    }
}

inline double computeVal(int u) {
    const Node &q = nd[u];
    double x0 = (q.a >= 0) ? val[q.a] : 0.0;
    switch (q.t) {
        case 1: return x0 + val[q.b];
        case 2: return x0 - val[q.b];
        case 3: return x0 * val[q.b];
        case 4: return exp(x0);
        case 5: return log(x0);
        case 6: return sin(x0);
        default: return 0.0;
    }
}

/* ---------- 输出：手写定点格式化（与 sol.cpp 相同） ---------- */
char *obuf;
size_t ocap, olen;

inline void flushOut() { if (olen) { fwrite(obuf, 1, olen, stdout); olen = 0; } }

inline void putNum(double x) {
    if (!(fabs(x) < 8e15)) {
        char t[512];
        int k = snprintf(t, sizeof t, "%.3f", x);
        if (olen + (size_t)k > ocap) flushOut();
        memcpy(obuf + olen, t, (size_t)k); olen += (size_t)k;
        return;
    }
    long long s = llround(x * 1000.0);
    if (s == 0) {
        if (olen + 5 > ocap) flushOut();
        memcpy(obuf + olen, "0.000", 5); olen += 5;
        return;
    }
    char t[32];
    int k = 0;
    if (s < 0) { t[k++] = '-'; s = -s; }
    long long ip = s / 1000, fp = s % 1000;
    char d[24];
    int m = 0;
    do { d[m++] = char('0' + ip % 10); ip /= 10; } while (ip);
    while (m) t[k++] = d[--m];
    t[k++] = '.';
    t[k++] = char('0' + fp / 100);
    t[k++] = char('0' + fp / 10 % 10);
    t[k++] = char('0' + fp % 10);
    if (olen + (size_t)k > ocap) flushOut();
    memcpy(obuf + olen, t, (size_t)k); olen += (size_t)k;
}

}  // namespace

int main() {
    // ---------- 1. 整块读入 ----------
    size_t cap = 1u << 22;
    char *buf = (char *)malloc(cap);
    size_t len = 0, got;
    while ((got = fread(buf + len, 1, cap - len - 1, stdin)) > 0) {
        len += got;
        if (len + 1 >= cap) { cap <<= 1; buf = (char *)realloc(buf, cap); }
    }
    buf[len] = '\0';
    char *p = buf;

    // ---------- 2. 解析（顺便判断「孩子编号 < 自己」） ----------
    int n = readInt(p);
    if (n > MAXN - 8) n = MAXN - 8;          // 防御：题面上界之外的输入不越界
    bool seq = true;
    for (int i = 0; i < n; ++i) {
        int t = readInt(p);
        nd[i].t = (unsigned char)t; nd[i].a = -1; nd[i].b = -1; nd[i].st = 0;
        if (t == 0) {
            val[i] = parseDouble(p);
        } else {
            if (t <= 3) {
                int x = readInt(p), y = readInt(p);
                nd[i].a = x; nd[i].b = y; used[x] = 1; used[y] = 1;
                if (x >= i || y >= i) seq = false;
            } else {
                int x = readInt(p);
                nd[i].a = x; used[x] = 1;
                if (x >= i) seq = false;
            }
            val[i] = computeVal(i);   // 孩子都更小就直接顺着算；否则回退路径会重算
        }
    }
    free(buf);

    // 唯一的输出结点 = 唯一没被引用的结点
    int out = 0;
    while (out < n && used[out]) ++out;
    if (out == n) out = n - 1;

    if (seq) {
        // ---------- 3a. 孩子编号都更小：下标序即拓扑序 ----------
        // 正向值传播已在解析时顺手做完，这里只剩反向一趟。
        g[out] = 1.0;
        for (int i = n - 1; i >= 0; --i) {
            if (nd[i].t != 0) gradPush(i);
        }
    } else {
        // ---------- 3b. 回退：显式栈 DFS（与 sol.cpp 同序） ----------
        int stTop = 0, cnt = 0;
        stk[stTop++] = out;
        while (stTop) {
            int x = stk[--stTop];
            if (x >= 0) {
                if (nd[x].st) continue;
                nd[x].st = 1;
                stk[stTop++] = ~x;
                Node &q = nd[x];
                if (q.b >= 0) stk[stTop++] = q.b;
                if (q.a >= 0) stk[stTop++] = q.a;
            } else {
                int u = ~x;
                Node &q = nd[u];
                if (q.st == 2) continue;
                q.st = 2;
                if (q.t != 0) val[u] = computeVal(u);
                orderArr[cnt++] = u;
            }
        }
        g[out] = 1.0;
        for (int k = cnt - 1; k >= 0; --k) {
            int u = orderArr[k];
            if (nd[u].t != 0) gradPush(u);
        }
    }

    // ---------- 4. 输出 ----------
    ocap = 512 + (size_t)n * 24;
    obuf = (char *)malloc(ocap);
    olen = 0;

    putNum(val[out]);
    if (olen + 1 > ocap) flushOut();
    obuf[olen++] = '\n';
    bool first = true;
    for (int i = 0; i < n; ++i) {
        if (nd[i].t != 0) continue;
        if (!first) { if (olen + 1 > ocap) flushOut(); obuf[olen++] = ' '; }
        first = false;
        putNum(g[i]);
    }
    if (olen + 1 > ocap) flushOut();
    obuf[olen++] = '\n';
    flushOut();
    return 0;
}
