// L3-029 还原文件 —— 深度优化版
//
// 与 sol.cpp 算法等价：64 位滚动哈希筛选 + 逐值校验 + DFS 回溯。
// 优化点（均实测有收益）：
//   1. fread 全量读入 + 手写整数解析（原版 scanf 占 120 ms / 133 ms）；
//   2. 滚动哈希改为 2^64 自然溢出（去掉两次 64 位取模除法），命中后仍用 memcmp 校验，
//      因此哈希只做加速、不影响正确性；
//   3. 纸条扁平存储（soff/slen/sv），按"首元素高度"分桶，位置 pos 只扫描可能匹配的桶，
//      桶内仍按编号升序，DFS 分支顺序与原版完全一致。
#include <cstdio>
#include <cstring>
#include <cstdint>

static const int MAXN = 100000 + 5;
static const int MAXM = 100 + 5;
static const int MAXV = 100000 + 100 + 5;   // ΣK = N + M - 1
static const int NVALS = 101;               // 高度 0..100

static char ibuf[1 << 21];                  // 约 1 MB，足够全部输入
static uint16_t H[MAXN];                    // 未切碎的半张纸
static uint16_t sv[MAXV];                   // 所有纸条首尾相接
static uint64_t preh[MAXN], pw[MAXN], shash[MAXM];
static uint16_t slen[MAXM];
static int soff[MAXM];
static int bstart[NVALS + 1], blist[MAXM];  // 按首元素高度分桶（桶内升序）
static char used[MAXM];
static int ans[MAXM], asz;

static int n, m;

static inline uint64_t subHash(int l, int k) {
    return preh[l + k] - preh[l] * pw[k];   // 模 2^64 自然溢出
}

static bool dfs(int pos, int cnt) {
    if (pos == n - 1) return cnt == m;
    const int b = H[pos];
    for (int t = bstart[b]; t < bstart[b + 1]; ++t) {
        const int j = blist[t];
        if (used[j]) continue;
        const int k = slen[j];
        if (pos + k > n) continue;
        if (shash[j] != subHash(pos, k)) continue;
        if (memcmp(sv + soff[j], H + pos, (size_t)k * sizeof(uint16_t)) != 0) continue;

        used[j] = 1;
        ans[asz++] = j + 1;
        if (dfs(pos + k - 1, cnt + 1)) return true;
        --asz;
        used[j] = 0;
    }
    return false;
}

int main() {
    size_t len = fread(ibuf, 1, sizeof(ibuf) - 1, stdin);
    ibuf[len] = '\0';
    const char *p = ibuf;

    auto readInt = [&]() -> int {
        while (*p && (*p < '0' || *p > '9')) ++p;
        int x = 0;
        while (*p >= '0' && *p <= '9') x = x * 10 + (*p++ - '0');
        return x;
    };

    n = readInt();
    if (n <= 0) return 0;
    for (int i = 0; i < n; ++i) H[i] = (uint16_t)readInt();

    m = readInt();
    int ptr = 0;
    for (int j = 0; j < m; ++j) {
        const int k = readInt();
        slen[j] = (uint16_t)k;
        soff[j] = ptr;
        for (int i = 0; i < k; ++i) sv[ptr++] = (uint16_t)readInt();
    }

    pw[0] = 1;
    for (int i = 1; i <= n; ++i) pw[i] = pw[i - 1] * 131u;
    preh[0] = 0;
    for (int i = 0; i < n; ++i) preh[i + 1] = preh[i] * 131u + H[i];

    for (int j = 0; j < m; ++j) {
        uint64_t h = 0;
        const uint16_t *s = sv + soff[j];
        for (int i = 0; i < (int)slen[j]; ++i) h = h * 131u + s[i];
        shash[j] = h;
    }

    // 分桶：桶内保持编号升序（计数排序，前缀和后倒序回填）
    for (int j = 0; j < m; ++j) ++bstart[sv[soff[j]] + 1];
    for (int v = 0; v < NVALS; ++v) bstart[v + 1] += bstart[v];
    {
        int fillPos[NVALS];
        for (int v = 0; v < NVALS; ++v) fillPos[v] = bstart[v];
        for (int j = 0; j < m; ++j) blist[fillPos[sv[soff[j]]]++] = j;
    }

    dfs(0, 0);

    char ob[8 * MAXM];
    size_t olen = 0;
    for (int i = 0; i < asz; ++i) {
        if (i) ob[olen++] = ' ';
        int v = ans[i];                       // 1..100，最多 3 位
        if (v >= 100) { ob[olen++] = (char)('0' + v / 100); v %= 100; }
        if (v >= 10 || ans[i] >= 10) ob[olen++] = (char)('0' + (v / 10) % 10);
        ob[olen++] = (char)('0' + v % 10);
    }
    ob[olen++] = '\n';
    fwrite(ob, 1, olen, stdout);
    return 0;
}
