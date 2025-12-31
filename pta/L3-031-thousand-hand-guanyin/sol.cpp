#include <cstdio>
#include <cstring>
#include <cstdint>
#include <vector>
#include <algorithm>
#include <queue>
using namespace std;

static const int NSYM = 26 + 676 + 17576;   // 长度 1/2/3 的符号总数
static const uint32_t KBASE = 18278;        // 边打包基数
static int tab[NSYM];                       // 符号 -> 编号

int main() {
    static vector<char> in;                 // 一次读入
    {
        size_t cap = 1 << 22, len = 0;
        in.resize(cap);
        for (;;) {
            if (len == cap) { cap <<= 1; in.resize(cap); }
            size_t r = fread(in.data() + len, 1, cap - len, stdin);
            if (!r) break;
            len += r;
        }
        in.resize(len + 1);
        in[len] = '\0';
    }
    const char *p = in.data();
    auto skipWS = [&] { while (*p == ' ' || *p == '\n' || *p == '\r' || *p == '\t') ++p; };

    skipWS();
    int n = 0;
    while (*p >= '0' && *p <= '9') n = n * 10 + (*p++ - '0');

    memset(tab, -1, sizeof(tab));
    int m = 0;
    vector<uint32_t> keyOf;                 // 编号 -> 3 字节编码
    keyOf.reserve(1024);
    vector<uint32_t> edges;                 // 打包的 (u,v)
    edges.reserve(n > 0 ? n : 1);

    int prev[16], cur[16], pc = 0;

    for (int i = 0; i < n; i++) {
        int cc = 0;
        skipWS();
        for (;;) {
            uint32_t key = 0;
            int len = 0;
            while (*p >= 'a' && *p <= 'z') {
                if (len < 3) key |= (uint32_t)(unsigned char)(*p) << (16 - 8 * len);
                ++len; ++p;
            }
            if (len > 3) len = 3;           // 防御性截断
            int v = (int)(key >> 16) - 'a';
            if (len >= 2) v = v * 26 + (int)((key >> 8) & 0xFF) - 'a';
            if (len >= 3) v = v * 26 + (int)(key & 0xFF) - 'a';
            int idx = (len == 1 ? 0 : (len == 2 ? 26 : 702)) + v;

            int id = tab[idx];
            if (id < 0) { id = tab[idx] = m++; keyOf.push_back(key); }
            cur[cc++] = id;

            if (*p == '.') { ++p; continue; }
            break;
        }
        if (i > 0 && cc == pc) {            // 位数不同 -> 无信息
            for (int j = 0; j < cc; j++)
                if (prev[j] != cur[j]) {    // 第一个不同位 -> 一条边
                    edges.push_back((uint32_t)prev[j] * KBASE + (uint32_t)cur[j]);
                    break;
                }
        }
        memcpy(prev, cur, sizeof(int) * cc);
        pc = cc;
    }

    sort(edges.begin(), edges.end());
    edges.erase(unique(edges.begin(), edges.end()), edges.end());

    vector<int> order(m), rankOf(m);        // 排名 <-> 编号
    for (int i = 0; i < m; i++) order[i] = i;
    sort(order.begin(), order.end(), [&](int a, int b) { return keyOf[a] < keyOf[b]; });
    for (int r = 0; r < m; r++) rankOf[order[r]] = r;

    for (auto &e : edges) {                 // 转到排名空间
        uint32_t u = e / KBASE, v = e % KBASE;
        e = (uint32_t)rankOf[u] * KBASE + (uint32_t)rankOf[v];
    }
    sort(edges.begin(), edges.end());
    edges.erase(unique(edges.begin(), edges.end()), edges.end());

    vector<int> start(m + 1, 0), adj(edges.size()), indeg(m, 0);
    for (uint32_t e : edges) start[(int)(e / KBASE) + 1]++;
    for (int i = 0; i < m; i++) start[i + 1] += start[i];
    {
        vector<int> pos(start.begin(), start.end() - 1);
        for (uint32_t e : edges) {
            int u = (int)(e / KBASE), v = (int)(e % KBASE);
            adj[pos[u]++] = v;
            indeg[v]++;
        }
    }

    priority_queue<int, vector<int>, greater<int>> pq;
    for (int i = 0; i < m; i++) if (!indeg[i]) pq.push(i);
    vector<int> ans;
    ans.reserve(m);
    while (!pq.empty()) {
        int u = pq.top(); pq.pop();
        ans.push_back(u);
        for (int k = start[u]; k < start[u + 1]; k++)
            if (--indeg[adj[k]] == 0) pq.push(adj[k]);
    }

    static char ob[1 << 17];
    size_t olen = 0;
    for (size_t i = 0; i < ans.size(); i++) {
        if (i) ob[olen++] = '.';
        uint32_t key = keyOf[order[ans[i]]];      // 解码输出
        ob[olen++] = (char)(key >> 16);
        if (key & 0xFF00) ob[olen++] = (char)((key >> 8) & 0xFF);
        if (key & 0x00FF) ob[olen++] = (char)(key & 0xFF);
    }
    ob[olen++] = '\n';
    fwrite(ob, 1, olen, stdout);
}
