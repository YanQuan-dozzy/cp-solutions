// L3-009 长城 —— 深度优化版
//
// 与 sol.cpp 完全等价（同一单调栈上凸壳，cross <= 0 弹栈）。
// 基线 222 ms 里约 165 ms 花在 1e5 次 scanf("%lld %lld")：MinGW 的 scanf 每次约 0.8 µs，
// 而凸壳本身只要 2 ms。优化项：
//   1) fread 一次读入全部输入 + 手写有符号整数解析：165 → 7.5 ms（读文件 4.4 + 转换 3.1）；
//   2) 坐标用 int32 存（|x| ≤ 10^9 < 2^31），叉积改用 int64：
//      |dx|, |dy| ≤ 2×10^9 - 1，单项 < 4×10^18，两项之差 < 8×10^18 < 9.22×10^18，
//      在 long long 内可证不溢出，省掉 __int128 的 128 位乘；
//   3) 单调栈换静态数组，去掉 vector 的一次分配与边界检查；
//   4) 输出走栈上小缓冲 + 一次 fwrite。
#include <cstdio>
#include <cstdint>
#include <cstring>

static const int MAXN = 100000;                        // 题面 N ≤ 10^5
static char ibuf[(MAXN * 26) + 64];                    // 每行最多 2×11 位 + 分隔符

static int32_t px[MAXN], py[MAXN];
static int32_t stk[MAXN];

static inline int readInt(const char *&p) {
    while (*p != '-' && (*p < '0' || *p > '9')) ++p;
    bool neg = false;
    if (*p == '-') { neg = true; ++p; }
    int v = 0;
    while (*p >= '0') v = v * 10 + (*p++ - '0');
    return neg ? -v : v;
}

int main() {
    size_t len = 0;
    for (;;) {
        size_t r = fread(ibuf + len, 1, sizeof(ibuf) - 1 - len, stdin);
        if (r == 0) break;
        len += r;
    }
    ibuf[len] = '\0';

    const char *p = ibuf;
    int n = readInt(p);
    for (int i = 0; i < n; ++i) {
        px[i] = readInt(p);
        py[i] = readInt(p);
    }

    int top = 0;                                       // stk[0..top-1]
    for (int i = 0; i < n; ++i) {
        while (top >= 2) {
            const int32_t a = stk[top - 2], b = stk[top - 1];
            const int64_t dx1 = (int64_t)px[b] - px[a];
            const int64_t dy1 = (int64_t)py[b] - py[a];
            const int64_t dx2 = (int64_t)px[i] - px[a];
            const int64_t dy2 = (int64_t)py[i] - py[a];
            if (dx1 * dy2 - dy1 * dx2 > 0) break;      // 严格左转才保留
            --top;
        }
        stk[top++] = i;
    }

    char obuf[24];
    int k = snprintf(obuf, sizeof(obuf), "%d\n", top - 1);
    fwrite(obuf, 1, (size_t)k, stdout);
    return 0;
}
