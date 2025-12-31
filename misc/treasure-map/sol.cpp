#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<string> g(n);
    for (int i = 0; i < n; ++i) {
        char buf[100005];
        scanf("%s", buf);
        g[i] = buf;
    }
    int islands = 0, treasure = 0;
    const int di[4] = {1, -1, 0, 0};
    const int dj[4] = {0, 0, 1, -1};
    vector<int> q;
    for (int si = 0; si < n; ++si) {
        for (int sj = 0; sj < m; ++sj) {
            if (g[si][sj] == '0') continue;
            ++islands;
            bool has = false;
            q.clear();
            q.push_back(si * m + sj);
            if (g[si][sj] >= '2') has = true;
            g[si][sj] = '0';
            size_t head = 0;
            while (head < q.size()) {
                int cur = q[head++];
                int i = cur / m, j = cur % m;
                for (int d = 0; d < 4; ++d) {
                    int ni = i + di[d], nj = j + dj[d];
                    if (ni < 0 || ni >= n || nj < 0 || nj >= m) continue;
                    if (g[ni][nj] == '0') continue;
                    if (g[ni][nj] >= '2') has = true;
                    g[ni][nj] = '0';
                    q.push_back(ni * m + nj);
                }
            }
            if (has) ++treasure;
        }
    }
    printf("%d %d\n", islands, treasure);
    return 0;
}
