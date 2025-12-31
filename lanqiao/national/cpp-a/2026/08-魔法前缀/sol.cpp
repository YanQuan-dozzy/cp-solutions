// 蓝桥杯 2026 国赛 C/C++ A 组 · H · 魔法前缀
// 题意：把所有单词的非空前缀建成 Trie；两人轮流选一个前缀 P，删除 P 及其整棵子树，空集合时轮到的人输。
// 做法：这是树上“删子树”的公平组合游戏。节点 u 的 SG 值 g(u) = XOR_{子节点 v} (g(v)+1)。
// 根不是前缀，但整棵树的 SG 即根节点的 g(root)；非零先手小蓝胜，零则小桥胜。
// 复杂度：O(字符串总长度)，按节点创建逆序递推 SG，避免递归爆栈。
#include <bits/stdc++.h>
using namespace std;

struct Node {
    array<int, 26> ch;
    int sg;
    Node() { ch.fill(-1); sg = 0; }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<Node> trie(1);

        for (int k = 0; k < n; ++k) {
            string w;
            cin >> w;
            int u = 0;
            for (char c : w) {
                int x = c - 'a';
                if (trie[u].ch[x] == -1) {
                    trie[u].ch[x] = (int)trie.size();
                    trie.emplace_back();
                }
                u = trie[u].ch[x];
            }
        }

        // 父节点先于子节点创建，逆序遍历即可保证子节点 SG 已算出。
        for (int u = (int)trie.size() - 1; u >= 0; --u) {
            int g = 0;
            for (int x = 0; x < 26; ++x) {
                int v = trie[u].ch[x];
                if (v != -1) g ^= (trie[v].sg + 1);
            }
            trie[u].sg = g;
        }

        cout << (trie[0].sg != 0 ? "XiaoLan" : "XiaoQiao") << '\n';
    }
    return 0;
}
