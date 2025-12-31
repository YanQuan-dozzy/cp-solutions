#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, K;
    cin >> N >> M >> K;

    vector<int> a(N);
    for (int i = 0; i < N; ++i) cin >> a[i];

    int pos = 0;
    stack<int> box;
    vector<int> branch;
    vector<vector<int>> ans;

    auto finishBranch = [&]() {
        if (!branch.empty()) {
            ans.push_back(branch);
            branch.clear();
        }
    };

    while (true) {
        if (branch.empty()) {
            if (!box.empty()) {
                branch.push_back(box.top());
                box.pop();
            } else if (pos < N) {
                branch.push_back(a[pos++]);
            } else {
                break;
            }
        } else {
            int last = branch.back();
            bool inserted = false;
            bool endBranch = false;

            if (!box.empty() && box.top() <= last) {
                branch.push_back(box.top());
                box.pop();
                inserted = true;
            } else {
                if (pos < N) {
                    int x = a[pos];
                    if (x <= last) {
                        branch.push_back(x);
                        ++pos;
                        inserted = true;
                    } else if ((int)box.size() < M) {
                        box.push(x);
                        ++pos;
                    } else {
                        endBranch = true;
                    }
                } else {
                    endBranch = true;
                }
            }

            if (inserted && (int)branch.size() == K) endBranch = true;
            if (endBranch) finishBranch();
        }
    }

    for (const auto& b : ans) {
        for (int i = 0; i < (int)b.size(); ++i) {
            if (i) cout << ' ';
            cout << b[i];
        }
        cout << '\n';
    }

    return 0;
}
