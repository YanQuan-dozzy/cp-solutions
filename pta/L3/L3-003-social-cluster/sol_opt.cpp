// L3-003 社交集群 —— 深度优化版
//
// 与 sol.cpp 算法完全一致（人以兴趣为桥做并查集），只是把输入从
// scanf("%d:") 换成 fread 全量缓冲 + 手写整数扫描。题面里 K 无显式上界，
// 最坏输入 (N=1000、每人 K=1000) 有 10^6 个整数，解析占了基线的几乎全部时间。
#include <bits/stdc++.h>

namespace io {

constexpr size_t BS = 1 << 16;
static char ibuf[BS];
static char* ip = ibuf;
static char* iend = ibuf;

inline bool refill() {
    size_t got = fread(ibuf, 1, BS, stdin);
    ip = ibuf;
    iend = ibuf + got;
    return got != 0;
}

// 跳过所有非数字字符（含行首的 ':'），读到下一个非负整数；EOF 返回 -1。
inline int nextInt() {
    for (;;) {
        if (ip >= iend && !refill()) return -1;
        char c = *ip;
        if (c >= '0' && c <= '9') break;
        ++ip;
    }
    int v = 0;
    for (;;) {
        if (ip >= iend && !refill()) return v;
        char c = *ip;
        if (c < '0' || c > '9') { ++ip; return v; }
        v = v * 10 + (c - '0');
        ++ip;
    }
}

}  // namespace io

static int fa[1005];

static inline int findSet(int x) {
    while (x != fa[x]) {
        fa[x] = fa[fa[x]];
        x = fa[x];
    }
    return x;
}

int main() {
    int n = io::nextInt();
    if (n <= 0) return 0;
    for (int i = 1; i <= n; ++i) fa[i] = i;

    static int firstHobby[1001];
    for (int i = 1; i <= n; ++i) {
        int k = io::nextInt();
        for (int j = 0; j < k; ++j) {
            int h = io::nextInt();
            int owner = firstHobby[h];
            if (!owner) {
                firstHobby[h] = i;
            } else {
                int a = findSet(i), b = findSet(owner);
                if (a != b) fa[a] = b;
            }
        }
    }

    static int cnt[1005];
    for (int i = 1; i <= n; ++i) ++cnt[findSet(i)];

    static int sz[1005];
    int groups = 0;
    for (int i = 1; i <= n; ++i)
        if (cnt[i] > 0) sz[groups++] = cnt[i];
    std::sort(sz, sz + groups, std::greater<int>());

    char obuf[8192];
    char* w = obuf;
    w += sprintf(w, "%d\n", groups);
    for (int i = 0; i < groups; ++i) {
        if (i) *w++ = ' ';
        w += sprintf(w, "%d", sz[i]);
    }
    *w++ = '\n';
    fwrite(obuf, 1, (size_t)(w - obuf), stdout);
    return 0;
}
