#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<int> st(100001, -1);   // -1 未出现；0 只被骂；1 被夸过
    for (int i = 0; i < n; ++i) {
        int id, v;
        cin >> id >> v;
        if (v == 1) st[id] = 1;
        else if (st[id] == -1) st[id] = 0;
    }
    bool first = true;
    for (int id = 0; id <= 100000; ++id) {
        if (st[id] == 0) {
            if (!first) cout << ' ';
            cout << id;
            first = false;
        }
    }
    if (first) cout << "NONE";
    cout << '\n';
    return 0;
}
