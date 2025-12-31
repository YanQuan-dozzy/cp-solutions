#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<vector<int>> a(n);
    for (int i = 0; i < n; ++i) {
        int m;
        scanf("%d", &m);
        a[i].resize(m);
        for (int j = 0; j < m; ++j) scanf("%d", &a[i][j]);
        sort(a[i].begin(), a[i].end());
        a[i].erase(unique(a[i].begin(), a[i].end()), a[i].end());
    }
    int k;
    scanf("%d", &k);
    while (k--) {
        int x, y;
        scanf("%d %d", &x, &y);
        --x; --y;
        size_t i = 0, j = 0;
        long long nc = 0;
        while (i < a[x].size() && j < a[y].size()) {
            if (a[x][i] == a[y][j]) { ++nc; ++i; ++j; }
            else if (a[x][i] < a[y][j]) ++i;
            else ++j;
        }
        long long nt = (long long)a[x].size() + (long long)a[y].size() - nc;
        printf("%.2f%%\n", 100.0 * nc / nt);
    }
    return 0;
}
