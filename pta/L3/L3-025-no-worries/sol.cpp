#include <bits/stdc++.h>
using namespace std;

namespace io {
static char buf[1 << 20];
static int len = 0, pos = 0;
inline int gc() {
    if (pos == len) {
        len = (int)fread(buf, 1, sizeof(buf), stdin);
        pos = 0;
        if (len <= 0) return -1;
    }
    return buf[pos++];
}
inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return -1;
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}
}  // namespace io

int main() {
    int n = io::readInt(), m = io::readInt();
    if (n <= 0) return 0;

    // ---- 建图：两趟计数排序构造 CSR ----
    // 第一趟：存边 + 统计出度
    vector<int> eu((size_t)m), ev((size_t)m), deg((size_t)n + 2, 0);
    for (int i = 0; i < m; ++i) {
        eu[i] = io::readInt();
        ev[i] = io::readInt();
        ++deg[eu[i]];
    }
    vector<int> head((size_t)n + 2, 0);
    for (int u = 1; u <= n; ++u) head[u + 1] = head[u] + deg[u];
    vector<int> adj((size_t)m), cur(head.begin(), head.end() - 1);
    for (int i = 0; i < m; ++i) adj[cur[eu[i]]++] = ev[i];
    // 现在 u 的出边是 adj[head[u] .. head[u+1])

    int A = io::readInt(), B = io::readInt();

    if (A == B) {  // 平凡情形：0 长度路径
        puts("1 Yes");
        return 0;
    }

    // ---- 单趟迭代 DFS，按后序求 f[u] = 从 u 到 B 的路径条数 ----
    // f 用 int 是安全的：A 到某点 u 的任一条路径，都可以接上 u→B 的任一条路径，
    // 故 f[u] ≤ f[A]；题目保证 f[A] ≤ 1e9 < INT_MAX，任何中间和都不会溢出。
    vector<int> f((size_t)n + 1, 0);
    vector<char> canB((size_t)n + 1, 0);  // 能否走到 B（独立于计数，不受溢出影响）
    vector<char> vis((size_t)n + 1, 0);
    vector<int> st;
    st.reserve((size_t)n + 1);

    f[B] = 1;      // 终点：到达即算一条路径，且不再展开
    canB[B] = 1;
    vis[B] = 1;

    bool ok = true;
    st.push_back(A);
    vis[A] = 1;

    while (!st.empty()) {
        int u = st.back();
        if (u > 0) {                 // 首次访问 —— 换成负值当“收尾标记”，再把孩子压栈
            st.back() = -u;
            for (int i = head[u], e = head[u + 1]; i < e; ++i) {
                int v = adj[i];
                if (!vis[v]) { vis[v] = 1; st.push_back(v); }
            }
        } else {                     // 孩子都已算完，收尾
            u = -u;
            st.pop_back();
            int s = 0;
            char c = 0;
            for (int i = head[u], e = head[u + 1]; i < e; ++i) {
                int v = adj[i];
                s += f[v];
                c |= canB[v];
            }
            f[u] = s;
            canB[u] = c;
            if (!c) ok = false;      // 从 A 走得到它，它却走不到 B → 不自洽
        }
    }

    printf("%d %s\n", f[A], ok ? "Yes" : "No");
    return 0;
}
