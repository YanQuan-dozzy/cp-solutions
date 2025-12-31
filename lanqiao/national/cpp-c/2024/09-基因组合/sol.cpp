#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

const int MAXB = 30;  // 因为 a[i] ≤ 1e9 < 2^30

struct TrieNode {
    TrieNode* child[2];
    int cnt;  // 经过该节点的数字个数
    
    TrieNode() {
        child[0] = child[1] = nullptr;
        cnt = 0;
    }
};

class Trie {
private:
    TrieNode* root;
    
public:
    Trie() {
        root = new TrieNode();
    }
    
    void insert(int x) {
        TrieNode* node = root;
        for (int i = MAXB; i >= 0; i--) {
            int bit = (x >> i) & 1;
            if (!node->child[bit]) {
                node->child[bit] = new TrieNode();
            }
            node = node->child[bit];
            node->cnt++;
        }
    }
    
    void remove(int x) {
        TrieNode* node = root;
        for (int i = MAXB; i >= 0; i--) {
            int bit = (x >> i) & 1;
            node = node->child[bit];
            node->cnt--;
        }
    }
    
    // 查询与 x 异或的最大值
    int queryMax(int x) {
        TrieNode* node = root;
        int res = 0;
        for (int i = MAXB; i >= 0; i--) {
            int bit = (x >> i) & 1;
            int want = bit ^ 1;
            if (node->child[want] && node->child[want]->cnt > 0) {
                res |= (1 << i);
                node = node->child[want];
            } else {
                node = node->child[bit];
            }
        }
        return res;
    }
    
    // 查询与 x 异或的最小值
    int queryMin(int x) {
        TrieNode* node = root;
        int res = 0;
        for (int i = MAXB; i >= 0; i--) {
            int bit = (x >> i) & 1;
            if (node->child[bit] && node->child[bit]->cnt > 0) {
                node = node->child[bit];
            } else {
                res |= (1 << i);
                node = node->child[bit ^ 1];
            }
        }
        return res;
    }
};

int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    Trie trie;
    
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        trie.insert(a[i]);
    }
    
    // 情况1：小蓝先选
    int ans1 = 0;
    for (int x : a) {
        trie.remove(x);
        int minXor = trie.queryMin(x);
        ans1 = max(ans1, minXor);
        trie.insert(x);
    }
    
    // 情况2：小桥先选
    int ans2 = 1e9;
    for (int x : a) {
        trie.remove(x);
        int maxXor = trie.queryMax(x);
        ans2 = min(ans2, maxXor);
        trie.insert(x);
    }
    
    cout << ans1 << " " << ans2 << endl;
    
    return 0;
}
