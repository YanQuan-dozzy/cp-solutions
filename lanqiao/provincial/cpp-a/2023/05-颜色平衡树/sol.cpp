// 蓝桥杯 2023 省赛 C/C++ A 组 · E · 颜色平衡树
// 题意：n <= 2e5 的有根树（输入保证父亲编号小于自己），每点一个颜色；
//       统计有多少个子树满足「子树内出现过的每种颜色，出现次数都相同」。
// 做法：DSU on tree（树上启发式合并）。维护
//         cntCol[c]：颜色 c 在当前子树里的出现次数
//         bucket[x]：出现次数恰为 x 的颜色种数
//         distinct  ：当前子树出现过的颜色种数
//         maxCnt    ：当前子树里单色出现次数的最大值
//       子树平衡 <=> bucket[maxCnt] == distinct。
//       先算轻儿子（算完清空），再算重儿子（保留数据），然后把轻儿子整棵加回来，
//       每个结点只会被加入 O(log n) 次。
// 复杂度：O(n log n) 时间、O(n) 空间（用显式栈模拟递归，深链不会爆栈）。
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200005;
int n;
int col[MAXN];
vector<int> ch[MAXN];
int fa[MAXN], sz[MAXN], heavy[MAXN];
int tin[MAXN], euler[MAXN], timer_;
int cntCol[MAXN];
int bucket[MAXN + 1];  // bucket[x]：出现次数为 x 的颜色个数，x 最大为 n
int distinct_, maxCnt;
long long ans;

inline void addNode(int v) {
    int c = col[v];
    if (cntCol[c] > 0) --bucket[cntCol[c]];
    else ++distinct_;
    ++cntCol[c];
    ++bucket[cntCol[c]];
    if (cntCol[c] > maxCnt) maxCnt = cntCol[c];
}

inline void removeNode(int v) {
    int c = col[v];
    --bucket[cntCol[c]];
    --cntCol[c];
    if (cntCol[c] > 0) ++bucket[cntCol[c]];
    else --distinct_;
}

struct Frame {
    int v;
    unsigned char keep;
    unsigned char phase;
    int ci, cj;
};

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; ++i) {
        scanf("%d%d", &col[i], &fa[i]);
        if (fa[i]) ch[fa[i]].push_back(i);
    }
    // 子树大小与重儿子：孩子编号一定大于父亲，从后往前递推即可
    for (int i = 1; i <= n; ++i) { sz[i] = 1; heavy[i] = -1; }
    for (int i = n; i >= 2; --i) {
        int p = fa[i];
        sz[p] += sz[i];
        if (heavy[p] == -1 || sz[i] > sz[heavy[p]]) heavy[p] = i;
    }
    // 先序遍历求 tin：子树在 euler 数组中恰为 [tin[v], tin[v]+sz[v]-1]
    {
        vector<int> stk;
        stk.push_back(1);
        while (!stk.empty()) {
            int v = stk.back();
            stk.pop_back();
            tin[v] = ++timer_;
            euler[timer_] = v;
            for (int u : ch[v]) stk.push_back(u);
        }
    }
    // 迭代模拟 DSU on tree
    vector<Frame> st;
    st.push_back({1, 1, 0, 0, 0});
    while (!st.empty()) {
        size_t idx = st.size() - 1;
        int v = st[idx].v;
        bool keep = st[idx].keep != 0;
        if (st[idx].phase == 0) {  // 逐个处理轻儿子，算完即清空
            int u = -1;
            while (st[idx].ci < (int)ch[v].size()) {
                int c = ch[v][st[idx].ci++];
                if (c != heavy[v]) { u = c; break; }
            }
            if (u != -1) { st.push_back({u, 0, 0, 0, 0}); continue; }
            st[idx].phase = 1;
        }
        if (st[idx].phase == 1) {  // 重儿子放在最后算，数据保留
            st[idx].phase = 2;
            if (heavy[v] != -1) { st.push_back({heavy[v], 1, 0, 0, 0}); continue; }
        }
        if (st[idx].phase == 2) {  // 轻儿子整棵加回来（重儿子已在里面，跳过）
            while (st[idx].cj < (int)ch[v].size()) {
                int c = ch[v][st[idx].cj++];
                if (c == heavy[v]) continue;
                int hi = tin[c] + sz[c] - 1;
                for (int i = tin[c]; i <= hi; ++i) addNode(euler[i]);
            }
            st[idx].phase = 3;
        }
        addNode(v);                                       // 加上自身
        if (bucket[maxCnt] == distinct_) ++ans;            // 子树是否颜色平衡
        if (!keep) {                                       // 轻儿子用完即清空
            int hi = tin[v] + sz[v] - 1;
            for (int i = tin[v]; i <= hi; ++i) removeNode(euler[i]);
            maxCnt = 0;
        }
        st.pop_back();
    }
    printf("%lld\n", ans);
    return 0;
}
