#include <bits/stdc++.h>
using namespace std;

struct Node {
    int val;
    int left = -1, right = -1;
    int parent = -1;
    int depth = 0;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<Node> tree;
    vector<int> roots;
    unordered_map<int, int> pos;

    auto insertNode = [&](int val) {
        int id = (int)tree.size();
        tree.push_back({val});

        if (tree.size() == 1) {
            roots.push_back(id);
            pos[val] = id;
            return;
        }

        int cur = roots[0];
        int parent = -1;

        while (cur != -1) {
            parent = cur;

            if (val < tree[cur].val) {
                if (tree[cur].left == -1) {
                    tree[cur].left = id;
                    break;
                }
                cur = tree[cur].left;
            } else {
                if (tree[cur].right == -1) {
                    tree[cur].right = id;
                    break;
                }
                cur = tree[cur].right;
            }
        }

        tree[id].parent = parent;
        tree[id].depth = tree[parent].depth + 1;
        pos[val] = id;
    };

    for (int i = 0; i < N; ++i) {
        int x;
        cin >> x;
        insertNode(x);
    }

    int M;
    cin >> M;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    while (M--) {
        string line;
        getline(cin, line);

        stringstream ss(line);
        vector<int> nums;
        string token;

        while (ss >> token) {
            if (!token.empty() &&
                (isdigit((unsigned char)token[0]) ||
                 (token[0] == '-' && token.size() > 1 &&
                  isdigit((unsigned char)token[1])))) {
                nums.push_back(stoi(token));
            }
        }

        bool ok = false;

        if (line.find("root") != string::npos) {
            ok = (nums.size() >= 1 && pos.count(nums[0]) && tree[pos[nums[0]]].parent == -1);
        } else if (line.find("siblings") != string::npos) {
            if (nums.size() >= 2 && pos.count(nums[0]) && pos.count(nums[1])) {
                int a = pos[nums[0]], b = pos[nums[1]];
                int pa = tree[a].parent, pb = tree[b].parent;
                ok = (pa != -1 && pa == pb);
            }
        } else if (line.find("parent") != string::npos) {
            if (nums.size() >= 2 && pos.count(nums[0]) && pos.count(nums[1])) {
                int a = pos[nums[0]], b = pos[nums[1]];
                ok = (tree[b].parent == a);
            }
        } else if (line.find("left child") != string::npos) {
            if (nums.size() >= 2 && pos.count(nums[0]) && pos.count(nums[1])) {
                int a = pos[nums[0]], b = pos[nums[1]];
                ok = (tree[b].left == a);
            }
        } else if (line.find("right child") != string::npos) {
            if (nums.size() >= 2 && pos.count(nums[0]) && pos.count(nums[1])) {
                int a = pos[nums[0]], b = pos[nums[1]];
                ok = (tree[b].right == a);
            }
        } else if (line.find("same level") != string::npos) {
            if (nums.size() >= 2 && pos.count(nums[0]) && pos.count(nums[1])) {
                int a = pos[nums[0]], b = pos[nums[1]];
                ok = (tree[a].depth == tree[b].depth);
            }
        }

        cout << (ok ? "Yes" : "No") << '\n';
    }

    return 0;
}
