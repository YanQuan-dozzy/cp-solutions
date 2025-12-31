// 蓝桥杯 2024 国赛 C/C++ A 组 · D · 旋转九宫格
// 题意：3×3 九宫格，每步任选一个 2×2 子区域顺时针旋转 90°，求到目标状态（1..9 行优先）的最少步数。
// 做法：状态总数仅 9! = 362880。允许操作只有顺时针旋转，是有向转移；
// 从目标态沿反向边（逆操作=逆时针）BFS 预处理，查表即“询问状态顺时针转到目标”的最少步数，
// 之后每次询问 O(1)。BFS 每态 4 个后继（左上/右上/左下/右下 2×2 块）。
// 复杂度：预处理 O(9!·4)，询问 O(T)；T ≤ 1e5。
#include <bits/stdc++.h>
using namespace std;

// 把 3×3 格子编码成长度 9 的字符串
string encode(int g[3][3]) {
    string s;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            s += char('0' + g[i][j]);
    return s;
}

// 以 (r,c) 为左上角的 2×2 块逆时针旋转 90°（顺时针操作的逆操作）。
// 允许的操作只有顺时针；BFS 从目标态沿反向边扩展，故转移取逆操作，
// 这样查表得到的才是“从询问状态顺时针转到目标态”的最少步数。
void rotateBlock(int g[3][3], int r, int c) {
    int a = g[r][c], b = g[r][c + 1];
    int cc = g[r + 1][c], d = g[r + 1][c + 1];
    g[r][c] = b; g[r][c + 1] = d;
    g[r + 1][c] = a; g[r + 1][c + 1] = cc;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    unordered_map<string, int> dist;
    queue<string> q;

    int target[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    string start = encode(target);
    dist[start] = 0;
    q.push(start);

    int blocks[4][2] = {{0, 0}, {0, 1}, {1, 0}, {1, 1}};

    while (!q.empty()) {
        string cur = q.front();
        q.pop();
        int g[3][3];
        for (int i = 0; i < 9; ++i) g[i / 3][i % 3] = cur[i] - '0';
        int d = dist[cur];
        for (auto &bl : blocks) {
            int h[3][3];
            memcpy(h, g, sizeof(h));
            rotateBlock(h, bl[0], bl[1]);
            string nxt = encode(h);
            if (!dist.count(nxt)) {
                dist[nxt] = d + 1;
                q.push(nxt);
            }
        }
    }

    int T;
    cin >> T;
    while (T--) {
        int g[3][3];
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                cin >> g[i][j];
        cout << dist[encode(g)] << '\n';
    }
    return 0;
}
