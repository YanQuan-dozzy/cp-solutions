#include <bits/stdc++.h>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

Node* insert(Node* root, int x) {
    if (!root) return new Node(x);
    if (x > root->val)
        root->left = insert(root->left, x);
    else
        root->right = insert(root->right, x);
    return root;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    Node* root = nullptr;
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        root = insert(root, x);
    }

    vector<int> level;
    queue<pair<Node*, int>> q;
    q.push({root, 1});
    int maxIndex = 0;

    while (!q.empty()) {
        auto [node, idx] = q.front();
        q.pop();

        level.push_back(node->val);
        maxIndex = max(maxIndex, idx);

        if (node->left) q.push({node->left, idx * 2});
        if (node->right) q.push({node->right, idx * 2 + 1});
    }

    for (int i = 0; i < (int)level.size(); ++i) {
        if (i) cout << ' ';
        cout << level[i];
    }
    cout << '\n';
    cout << (maxIndex == n ? "YES" : "NO") << '\n';

    return 0;
}
