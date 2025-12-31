#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <vector>
using namespace std;

struct Node {
    int t, a, b;
    unsigned char st;      // 0 未访问 / 1 已入栈待提交 / 2 已提交
};

// 快速十进制解析：数字总长 ≤ 15 位时 (double)N / 10^k 为一次正确舍入的除法，
// 与 strtod 逐位相同；指数形式或超长数字回退 strtod。
static inline double parseDouble(char *&p) {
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

    auto readInt = [&]() -> int {
        while (*p && (*p < '0' || *p > '9') && *p != '-') ++p;
        bool neg = false;
        if (*p == '-') { neg = true; ++p; }
        int v = 0;
        while (*p >= '0' && *p <= '9') { v = v * 10 + (*p - '0'); ++p; }
        return neg ? -v : v;
    };

    int n = readInt();
    vector<Node>   nd(n);
    vector<double> val(n, 0.0), g(n, 0.0);
    vector<char>   used(n, 0);

    for (int i = 0; i < n; ++i) {
        int t = readInt();
        nd[i].t = t; nd[i].a = -1; nd[i].b = -1; nd[i].st = 0;
        if (t == 0) {
            val[i] = parseDouble(p);
        } else if (t <= 3) {
            int x = readInt(), y = readInt();
            nd[i].a = x; nd[i].b = y; used[x] = 1; used[y] = 1;
        } else {
            int x = readInt();
            nd[i].a = x; used[x] = 1;
        }
    }
    free(buf);                          // 输入缓冲用完即释放，给图数据让出缓存

    // ---------- 2. 唯一的输出结点 = 唯一没被引用的结点 ----------
    int out = 0;
    while (out < n && used[out]) ++out;
    if (out == n) out = n - 1;
    vector<char>().swap(used);

    // ---------- 3. DFS：后序提交 = 拓扑序，提交时顺便求值 ----------
    vector<int> order; order.reserve(n);
    vector<int> stk;   stk.reserve(2 * n);
    stk.push_back(out);
    while (!stk.empty()) {
        int x = stk.back(); stk.pop_back();
        if (x >= 0) {                                    // 首次进入
            if (nd[x].st) continue;                      // 已完成 → 只跳过这一份重复条目
            nd[x].st = 1;                                // 关键：出栈时才标记
            stk.push_back(~x);                           // 压入后序提交标记
            Node &q = nd[x];
            if (q.b >= 0) stk.push_back(q.b);
            if (q.a >= 0) stk.push_back(q.a);
        } else {                                         // 后序提交：操作数已全部就绪
            int u = ~x;
            Node &q = nd[u];
            if (q.st == 2) continue;
            q.st = 2;
            double x0 = (q.a >= 0) ? val[q.a] : 0.0;
            switch (q.t) {
                case 0: break;
                case 1: val[u] = x0 + val[q.b]; break;
                case 2: val[u] = x0 - val[q.b]; break;
                case 3: val[u] = x0 * val[q.b]; break;
                case 4: val[u] = exp(x0);       break;
                case 5: val[u] = log(x0);       break;
                default: val[u] = sin(x0);      break;
            }
            order.push_back(u);
        }
    }

    // ---------- 4. 反向：后序倒着走 ----------
    g[out] = 1.0;
    for (int k = (int)order.size() - 1; k >= 0; --k) {
        int u = order[k];
        double gu = g[u];
        if (gu == 0.0) continue;
        const Node &q = nd[u];
        switch (q.t) {
            case 1: g[q.a] += gu;             g[q.b] += gu;             break;
            case 2: g[q.a] += gu;             g[q.b] -= gu;             break;
            case 3: g[q.a] += gu * val[q.b];  g[q.b] += gu * val[q.a];  break;
            case 4: g[q.a] += gu * val[u];                             break;
            case 5: g[q.a] += gu / val[q.a];                           break;
            case 6: g[q.a] += gu * cos(val[q.a]);                      break;
            default: break;
        }
    }

    // ---------- 5. 输出：手写定点格式化 ----------
    size_t ocap = 512 + (size_t)n * 24;
    char  *obuf = (char *)malloc(ocap);
    size_t olen = 0;
    auto flushOut = [&]() { if (olen) { fwrite(obuf, 1, olen, stdout); olen = 0; } };
    auto putNum = [&](double x) {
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
        char t[32]; int k = 0;
        if (s < 0) { t[k++] = '-'; s = -s; }
        long long ip = s / 1000, fp = s % 1000;
        char d[24]; int m = 0;
        do { d[m++] = char('0' + ip % 10); ip /= 10; } while (ip);
        while (m) t[k++] = d[--m];
        t[k++] = '.';
        t[k++] = char('0' + fp / 100);
        t[k++] = char('0' + fp / 10 % 10);
        t[k++] = char('0' + fp % 10);
        if (olen + (size_t)k > ocap) flushOut();
        memcpy(obuf + olen, t, (size_t)k); olen += (size_t)k;
    };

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
