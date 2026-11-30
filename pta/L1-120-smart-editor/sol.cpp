#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N)) return 0;
    string T;
    cin >> T;

    while (N--) {
        int op;
        cin >> op;
        if (op == 1) {
            string s1;
            cin >> s1;
            vector<int> pos;
            int L = (int)T.size(), M = (int)s1.size();
            for (int i = 0; i + M <= L && (int)pos.size() < 3; ++i) {
                if (T.compare(i, M, s1) == 0) pos.push_back(i);
            }
            if (pos.empty()) {
                cout << -1 << '\n';
            } else {
                for (int k = 0; k < (int)pos.size(); ++k) {
                    if (k) cout << ' ';
                    cout << pos[k];
                }
                cout << '\n';
            }
        } else if (op == 2) {
            int p;
            string s2;
            cin >> p >> s2;
            T.insert(p, s2);       // 真实规则：插入整个 s2（非仅首字符）
            cout << T << '\n';
        } else {
            int l, r;
            cin >> l >> r;
            reverse(T.begin() + l, T.begin() + r + 1);
            cout << T << '\n';
        }
    }
    return 0;
}
