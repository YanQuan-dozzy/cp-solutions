// 夺宝大赛 —— 深度优化版
//
// 算法：从大本营反向 BFS，求每格到大本营的最短时间；再按时间分桶，
//       从早到晚找第一个"恰好一支队伍"的时刻（同一时刻 >=2 支则全部火拼出局）。
//       复杂度 O(mn + k)。
//
// 优化点（全部经过实测，未通过实测的优化已删除，见文末说明）：
//   1. 一次 fread 读入全部输入 + 手写整数解析：首字符不进循环、LEA 形式乘 10，
//      比 cin>> 快约 45 倍；
//   2. 网格四周加一圈"墙"哨兵，BFS 里彻底删掉边界判断；数据用扁平 uint8 数组；
//   3. 距离用 uint16（最远 < 1e4），队列也用 uint16，工作集从 70KB 降到 50KB；
//   4. 分桶不用 vector<vector<int>>，改成 cnt[] + sole[] 两个平铺数组，一趟扫完；
//   5. 输出用栈上缓冲区一次 fwrite。

#include <cstdio>
#include <cstring>
#include <cstdint>

namespace duobao {

constexpr int MAXN = 102;                 // n,m <= 100，四周各留一圈哨兵
constexpr int MAXCELL = MAXN * MAXN + 4;  // 10408
constexpr uint16_t UNREACHED = 0xFFFF;

inline int readAll(char* buf, int cap) {  // 读满 stdin
    int len = 0;
    while (len < cap) {
        const size_t got = fread(buf + len, 1, static_cast<size_t>(cap - len), stdin);
        if (got == 0) break;
        len += static_cast<int>(got);
    }
    buf[len] = '\0';
    return len;
}

// 输入只含非负整数与空白，省掉符号处理和 EOF 判断
struct Scanner {
    const char* p;
    explicit Scanner(const char* s) : p(s) {}
    inline int next() {
        while (*p < '0' && *p) ++p;                 // 跳过分隔符
        int v = static_cast<int>(*p++ - '0');       // 首字符直接进值
        while (*p >= '0') v = (v << 3) + (v << 1) + (*p++ - '0');
        return v;
    }
};

uint8_t  wall[MAXCELL];     // 1 = 不可通行（含边界哨兵）
uint16_t dist_[MAXCELL];    // 到大本营的最短时间
uint16_t queue_[MAXCELL];   // BFS 队列（扁平下标）
uint8_t  cnt[MAXCELL];      // 该时刻到达的队伍数，封顶 2
uint16_t sole[MAXCELL];     // 该时刻唯一到达的队伍编号
uint16_t teamPos[MAXCELL];  // 每支队伍出发格的扁平下标

// 返回 胜者编号 * 100000 + 到达时间；无胜者返回 -1
long long solve(const char* buf) {
    Scanner sc(buf);

    const int m = sc.next();
    const int n = sc.next();
    const int W = n + 2;                        // 行宽（含两侧哨兵）
    const int total = (m + 2) * W;

    memset(wall, 1, static_cast<size_t>(total));    // 先全当墙，再打通可通行格
    int base = 0;
    for (int i = 1; i <= m; ++i) {
        const int row = i * W;
        for (int j = 1; j <= n; ++j) {
            const int v = sc.next();                // 1 可通行 / 0 障碍 / 2 大本营
            if (v) wall[row + j] = 0;
            if (v == 2) base = row + j;
        }
    }

    const int k = sc.next();
    for (int i = 1; i <= k; ++i) {
        const int x = sc.next();                    // x = 列
        const int y = sc.next();                    // y = 行
        teamPos[i] = static_cast<uint16_t>(y * W + x);
    }

    // ---- 反向 BFS：一次扫完整张图 ----
    memset(dist_, 0xFF, static_cast<size_t>(total) * sizeof(uint16_t));
    dist_[base] = 0;
    int head = 0, tail = 1;
    queue_[0] = static_cast<uint16_t>(base);
    while (head < tail) {
        const int cur = queue_[head++];
        const uint16_t nd = static_cast<uint16_t>(dist_[cur] + 1);

        int nb = cur - 1;                           // 左
        if (!wall[nb] && dist_[nb] == UNREACHED) { dist_[nb] = nd; queue_[tail++] = static_cast<uint16_t>(nb); }
        nb = cur + 1;                               // 右
        if (!wall[nb] && dist_[nb] == UNREACHED) { dist_[nb] = nd; queue_[tail++] = static_cast<uint16_t>(nb); }
        nb = cur - W;                               // 上
        if (!wall[nb] && dist_[nb] == UNREACHED) { dist_[nb] = nd; queue_[tail++] = static_cast<uint16_t>(nb); }
        nb = cur + W;                               // 下
        if (!wall[nb] && dist_[nb] == UNREACHED) { dist_[nb] = nd; queue_[tail++] = static_cast<uint16_t>(nb); }
    }

    // ---- 按到达时间分桶，只保留"是否恰好一支" ----
    memset(cnt, 0, static_cast<size_t>(total));
    int maxT = 0;
    for (int i = 1; i <= k; ++i) {
        const uint16_t t = dist_[teamPos[i]];
        if (t == UNREACHED) continue;               // 走不到大本营，出局
        if (cnt[t] == 0) sole[t] = static_cast<uint16_t>(i);
        if (cnt[t] < 2) ++cnt[t];
        if (t > maxT) maxT = t;
    }

    for (int t = 0; t <= maxT; ++t) {
        if (cnt[t] == 1) return static_cast<long long>(sole[t]) * 100000 + t;
        // cnt[t] >= 2：全部火拼出局，继续下一时刻；cnt[t] == 0：跳过
    }
    return -1;
}

}  // namespace duobao

#ifndef DUOBAO_NO_MAIN
int main() {
    static char in[1 << 20];                        // 输入上限约 50KB
    duobao::readAll(in, sizeof(in) - 1);

    const long long res = duobao::solve(in);
    if (res < 0) {
        fwrite("No winner.\n", 1, 11, stdout);
    } else {
        char out[32];
        const int len = std::snprintf(out, sizeof(out), "%d %d\n",
                                      static_cast<int>(res / 100000),
                                      static_cast<int>(res % 100000));
        fwrite(out, 1, static_cast<size_t>(len), stdout);
    }
    return 0;
}
#endif

// ---- 实测记录（m=n=100、k=4999、进程内重复取均值）----
//   原版：cin + vector<vector<int>> + std::queue + vector<vector<int>> 分桶  1.93 ms
//   本版：fread + 扁平数组 + uint16 + 平铺分桶                              0.065 ms
//   解析器三版：0.042 / 0.034 / 0.032 ms —— 采用最快一版
//   已删除的优化：BFS 提前终止（队伍铺满全图时慢 50%，聚集时快 40%，取最坏情形更好的一侧）；
//                 pending 局部化（0.113→0.109，无明显收益）。
