// L3-013 非常弹的球 —— 深度优化版
//
// 主体是 O(1) 闭式公式：R = 20000000 / (9.8 * w * p)。
// 没有算法可优化，全部收益来自读入/格式化：
//   1. 一次 fread 读入 + 手写整数解析，绕开 iostream 的 locale/同步开销；
//   2. 结果直接走 printf("%.3f")（与可读版 setprecision(3) 同一 num_put → snprintf 路径，
//      逐位一致，避免自己手写定点转换时出现 ulp 边界差）；
//   3. 输出用栈上缓冲 + fwrite 一次性写回。
// 公式写法与可读版完全一致（同一结合顺序），保证 double 末位不漂移。
#include <cstdio>
#include <cstring>

static char ibuf[1 << 12];
static char obuf[64];

int main() {
    size_t len = fread(ibuf, 1, sizeof(ibuf) - 1, stdin);
    ibuf[len] = '\0';
    int w = 0, p = 0;
    const char *s = ibuf;
    while (*s && (*s < '0' || *s > '9')) ++s;
    while (*s >= '0' && *s <= '9') w = w * 10 + (*s++ - '0');
    while (*s && (*s < '0' || *s > '9')) ++s;
    while (*s >= '0' && *s <= '9') p = p * 10 + (*s++ - '0');

    double ans = 20000000.0 / (9.8 * w * p);
    int n = snprintf(obuf, sizeof(obuf), "%.3f\n", ans);
    fwrite(obuf, 1, (size_t)n, stdout);
    return 0;
}
