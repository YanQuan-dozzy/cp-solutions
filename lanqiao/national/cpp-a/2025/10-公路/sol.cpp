#include<bits/stdc++.h>
#define ll long long
using namespace std;

const int N = 500010;
int n;
ll ans;
struct edge { int v, w; };
vector<edge> e[N];
int siz[N];
int block[N]; // block[w] 记录当前路径上颜色 w 所在的连通块大小
int cnt;      // 记录总共有多少种颜色出现过
bool has_color[N]; // 辅助统计颜色总数

// 第一次 DFS：计算子树大小
void dfs1(int x, int fa) {
    siz[x] = 1;
    for(auto &ed : e[x]) {
        if(ed.v != fa) {
            dfs1(ed.v, x);
            siz[x] += siz[ed.v];
        }
    }
}

// 第二次 DFS：计算每种颜色切分后的连通块贡献
void dfs2(int x, int fa) {
    for(auto &ed : e[x]) {
        int v = ed.v;
        int w = ed.w;
        if(v == fa) continue;

        // 核心逻辑：进入 v 子树前
        // 边 (x, v) 的颜色是 w，这对于颜色 w 来说是一个切断点
        int old_block = block[w]; // 1. 备份：当前 w 连通块的大小（包含 v 子树）
        block[w] = siz[v];        // 2. 更新：进入 v 后，v 所在的 w 连通块大小即为 siz[v]

        dfs2(v, x);

        // 回溯后：结算 v 子树内剩余的那个连通块
        // 此时 block[w] 存储的是 v 子树内“紧贴”着 v 的那个连通块的大小
        ans += (ll)block[w] * (block[w] - 1);

        // 3. 恢复并更新父节点环境：
        // 回到 x，x 所在的 w 连通块大小应该是 原大小 减去 被切断的 v 子树大小
        block[w] = old_block - siz[v];
    }
}

int main() {
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    cin >> n;
    
    // 特判 n=1
    if (n == 1) {
        cout << 0 << "\n";
        return 0;
    }

    for(int i = 0; i < n - 1; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        e[u].push_back({v, w});
        e[v].push_back({u, w});
        if(!has_color[w]) {
            has_color[w] = true;
            cnt++;
        }
    }

    // 初始化所有出现过的颜色的连通块大小为 n
    // 逻辑上：一开始整棵树对于任何颜色都是连通的
    for(int i = 1; i <= 500000; i++) {
        if(has_color[i]) block[i] = n;
    }

    dfs1(1, 0);
    dfs2(1, 0);

    // 循环结束后，对于每种颜色，根节点所在的连通块还没有被结算
    // 因为我们只在“回溯经过该颜色的边”时结算子树，根节点上方没有边
    for(int i = 1; i <= 500000; i++) {
        if(has_color[i]) {
            ans += (ll)block[i] * (block[i] - 1);
        }
    }

    // 答案 = 总颜色数 * n(n-1) - 不需要通行证的路径数
    cout << (ll)cnt * n * (n - 1) - ans << "\n";

    return 0;
}
