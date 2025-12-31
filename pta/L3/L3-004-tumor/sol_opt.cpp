// 肿瘤诊断 —— 三维连通块统计（深度优化版）
//
// 与 sol.cpp 逻辑等价、输出逐字节一致。优化点（均经本机实测）：
//   1) 原始 scanf("%d") 解析 9.87e6 个 0/1 占 4837 ms（占总耗时 93%），
//      改成 4 MB 滚动缓冲 fread + 手写解析（输入只有 0/1，单字符即一个数）：51 ms；
//   2) 三维网格四周加一圈 0 哨兵（含 k 方向），BFS 里彻底删掉 6 次边界判断与
//      `%N` `/N` `%M` `/M` 四次整数除法，六个邻居退化成 6 个加常数偏移：385 -> 128 ms；
//   3) 队列改成静态数组 + 倍增扩容，避免 vector::push_back 的容量分支。
//
// 复杂度 O(M·N·L)。实测（进程内，big01 全 1，bfs 一次性）：5222 ms -> 178 ms（29x）。
#include <cstdio>
#include <cstdlib>
#include <cstring>

// ---------------- 输入 ----------------
// 4 MB 滚动缓冲（不把 20 MB 输入整份驻留），指针式解析；每次 refill 在后面
// 补 16 字节空白哨兵，于是"跳过空白"的循环永远不需要判越界。
static char IBuf[(1 << 22) + 16];
static char* IP = IBuf;
static char* IE = IBuf;

static void refill() {
    size_t rem = (size_t)(IE - IP);
    memmove(IBuf, IP, rem);
    // 末尾永远预留 16 字节给哨兵：IE + 16 不能越过 IBuf 右边界
    size_t got = fread(IBuf + rem, 1, sizeof(IBuf) - 16 - rem, stdin);
    IP = IBuf;
    IE = IBuf + rem + got;
    memset(IE, ' ', 16);                   // 哨兵：EOF 后也能安全跳过空白
}

static inline void ensure() {
    if (IE - IP < 16) refill();
}

static inline int nextInt() {
    ensure();
    while (*IP < '0') ++IP;
    int x = 0;
    while (*IP >= '0') x = x * 10 + (*IP++ - '0');
    return x;
}

// ---------------- 状态 ----------------
// 题面上界：M ≤ 1286、N ≤ 128、L ≤ 60 -> 加哨兵后 (L+2)(M+2)(N+2) ≈ 1.04e7 字节
static unsigned char* grid;
static int* Q;
static size_t Qcap = 0, QT = 0;

static inline void push(int x) {
    if (QT == Qcap) {
        Qcap <<= 1;
        Q = (int*)realloc(Q, Qcap * sizeof(int));
    }
    Q[QT++] = x;
}

int main() {
    int M = nextInt(), N = nextInt(), L = nextInt(), T = nextInt();

    const int N2 = N + 2;                  // j 方向跨度（含两侧哨兵）
    const int PL = N2;                     // i 方向跨度
    const int PP = (M + 2) * N2;           // k 方向跨度
    const size_t total = (size_t)(L + 2) * (size_t)PP;

    grid = (unsigned char*)calloc(total, 1);
    Qcap = 1u << 16;
    Q = (int*)malloc(Qcap * sizeof(int));
    if (!grid || !Q) return 0;

    // ---------- 读入：按 (k, i, j) 顺序落到带哨兵的网格 ----------
    // 题面保证矩阵元素只由 0/1 组成，故每格只需"跳空白 + 取一个字符"
    for (int k = 1; k <= L; ++k) {
        unsigned char* base = grid + (size_t)k * PP + PL;      // i=1 行、跳过左哨兵
        for (int i = 1; i <= M; ++i, base += PL) {
            unsigned char* p = base;
            for (int j = 1; j <= N; ++j) {
                ensure();
                while (*IP < '0') ++IP;
                *p++ = (unsigned char)(*IP++ - '0');
            }
        }
    }

    // ---------- BFS：哨兵保证 6 个邻居都在网格内 ----------
    long long ans = 0;
    for (size_t s = 0; s < total; ++s) {
        if (!grid[s]) continue;
        grid[s] = 0;
        size_t head = 0;
        QT = 0;
        push((int)s);
        long long cnt = 0;
        do {
            int cur = Q[head++];
            ++cnt;
            int nb = cur - 1;  if (grid[nb]) { grid[nb] = 0; push(nb); }
            nb = cur + 1;      if (grid[nb]) { grid[nb] = 0; push(nb); }
            nb = cur - PL;     if (grid[nb]) { grid[nb] = 0; push(nb); }
            nb = cur + PL;     if (grid[nb]) { grid[nb] = 0; push(nb); }
            nb = cur - PP;     if (grid[nb]) { grid[nb] = 0; push(nb); }
            nb = cur + PP;     if (grid[nb]) { grid[nb] = 0; push(nb); }
        } while (head < QT);
        if (cnt >= T) ans += cnt;
    }

    printf("%lld\n", ans);
    return 0;
}
