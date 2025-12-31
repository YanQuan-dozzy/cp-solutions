// 至多删三个字符 —— 滚动 DP（深度优化版）
//
// 与 sol.cpp 逐字节一致（同一递推式、同一去重项），优化点：
//   1) getline(cin, s) 换成 fread 全量读入 + 直接扫描行尾 —— 原版光是这一项就占 85% 的时间；
//   2) 去重项 f[q][k] 里 k = q-i+j+1 ∈ [0,3]、q < i，故 q >= i-j-1 >= i-4：只需要最近 5 行。
//      32 MB 的 vector<array<ll,4>> 换成 5x8 静态环（前 4 列是零填充），工作集 32 MB -> 320 B；
//   3) 每行前面补 4 个 0，让 row[b+j] 的越界（b<0）退化成「读 0」，去重的三个判断
//      全部变成下标 clamp —— 内层零分支，随机串上不再有分支预测失败；
//   4) 上一行 4 个值常驻寄存器，j = 0..3 手工展开。
//
// 复杂度仍是 O(4n)。实测（min of 7，进程级，n = 10^6）见 README。
#include <cstdio>

typedef long long ll;

static char IN[1 << 21];
static char OUT[64];

// RP[s][0..3] 恒为 0（填充），RP[s][4+j] = f[i][j]（i % 5 == s）
static ll RP[5][8];

int main() {
    size_t len = 0, r;
    while ((r = fread(IN + len, 1, sizeof(IN) - 1, stdin)) > 0) len += r;
    if (len == 0) return 0;                        // 等价于 getline 读到 EOF 失败
    int n = 0;
    while ((size_t)n < len && IN[n] != '\n') ++n;  // getline 语义：截到 '\n' 为止

    for (int s = 0; s < 5; ++s) {                  // 只有第 0 行非零：f[0][0] = 1
        RP[s][4] = RP[s][5] = RP[s][6] = RP[s][7] = 0;
    }
    RP[0][4] = 1;
    ll p0 = 1, p1 = 0, p2 = 0, p3 = 0;             // 上一行 f[i-1][0..3]

    int lastQ[26], lastSlot[26];
    // 未出现过的字符记一个极小的位置，使 b = q-i+5 远小于 0，四个下标全部 clamp 到填充位
    for (int c = 0; c < 26; ++c) { lastQ[c] = -1000000; lastSlot[c] = 0; }

    int prev = 0;                                  // (i-1) % 5
    for (int i = 1; i <= n; ++i) {
        int c = IN[i - 1] - 'a';
        if (c < 0 || c > 25) c = 0;                // 题面保证只含小写字母，此处仅防越界
        int q = lastQ[c];
        // b = q-i+5：j 项的下标为 b+j，b+j < 0 时 clamp 到 0（填充位，值为 0）
        int b = q - i + 5;
        const ll* row = RP[lastSlot[c]];
        int b1 = b + 1, b2 = b + 2, b3 = b + 3;
        ll c0 = p0 - row[b < 0 ? 0 : b];
        ll c1 = p0 + p1 - row[b1 < 0 ? 0 : b1];
        ll c2 = p1 + p2 - row[b2 < 0 ? 0 : b2];
        ll c3 = p2 + p3 - row[b3 < 0 ? 0 : b3];
        if (i < 4) { if (i < 3) c3 = 0; if (i < 2) c2 = 0; }

        int cur = prev + 1; if (cur == 5) cur = 0;
        RP[cur][4] = c0; RP[cur][5] = c1; RP[cur][6] = c2; RP[cur][7] = c3;
        lastQ[c] = i - 1; lastSlot[c] = prev;      // f[i-1] 落在 RP[prev]
        prev = cur;
        p0 = c0; p1 = c1; p2 = c2; p3 = c3;
    }

    ll ans = p0;
    if (n >= 1) ans += p1;                         // 原版只累加 j <= n 的项
    if (n >= 2) ans += p2;
    if (n >= 3) ans += p3;

    int o = snprintf(OUT, sizeof(OUT), "%lld\n", ans);
    fwrite(OUT, 1, (size_t)o, stdout);
    return 0;
}
