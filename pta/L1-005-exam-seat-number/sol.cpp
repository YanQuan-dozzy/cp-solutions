#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<pair<string, int>> seat(n + 1);
    for (int i = 0; i < n; ++i) {
        string id;
        int test, exam;
        cin >> id >> test >> exam;
        seat[test] = {id, exam};
    }
    int m;
    cin >> m;
    while (m--) {
        int test;
        cin >> test;
        cout << seat[test].first << ' ' << seat[test].second << '\n';
    }
    return 0;
}
