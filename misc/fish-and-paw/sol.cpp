#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<vector<int>> owners(m + 1);
    for (int i = 1; i <= n; ++i) {
        int k;
        scanf("%d", &k);
        for (int j = 0; j < k; ++j) {
            int x;
            scanf("%d", &x);
            owners[x].push_back(i);
        }
    }
    vector<int> mark(n + 1, 0);
    int stamp = 0;
    int q;
    scanf("%d", &q);
    while (q--) {
        int a, b;
        scanf("%d %d", &a, &b);
        ++stamp;
        for (int id : owners[a]) mark[id] = stamp;
        int cnt = 0;
        for (int id : owners[b]) if (mark[id] == stamp) ++cnt;
        printf("%d\n", cnt);
    }
    return 0;
}
