#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<string> a(n);
    for (int i = 0; i < n; ++i) {
        char buf[32];
        scanf("%31s", buf);
        a[i] = buf;
    }
    vector<vector<char>> edge(n, vector<char>(n, 0));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            if (i != j && (a[i][j] == 'W' || a[j][i] == 'L')) edge[i][j] = 1;

    const int FULL = (1 << n) - 1;
    vector<char> g((size_t)(1 << n) * n, 0);
    for (int mask = FULL; mask >= 1; --mask) {
        for (int last = 0; last < n; ++last) {
            if (!((mask >> last) & 1)) continue;
            bool ok = false;
            if (mask == FULL) {
                ok = (last != 0 && edge[last][0]);
            } else {
                int rem = FULL ^ mask;
                while (rem) {
                    int b = __builtin_ctz((unsigned)rem);
                    rem &= rem - 1;
                    if (edge[last][b] && g[(size_t)(mask | (1 << b)) * n + b]) { ok = true; break; }
                }
            }
            g[(size_t)mask * n + last] = ok;
        }
    }

    int start = 0;
    if (!g[(size_t)(1 << start) * n + start]) {
        puts("No Solution");
        return 0;
    }
    vector<int> ans;
    ans.push_back(start + 1);
    int mask = 1 << start, last = start;
    for (int step = 1; step < n; ++step) {
        int pick = -1;
        for (int v = 0; v < n; ++v) {
            if ((mask >> v) & 1) continue;
            if (edge[last][v] && g[(size_t)(mask | (1 << v)) * n + v]) { pick = v; break; }
        }
        if (pick < 0) { puts("No Solution"); return 0; }
        ans.push_back(pick + 1);
        mask |= 1 << pick;
        last = pick;
    }
    for (int i = 0; i < n; ++i) {
        if (i) printf(" ");
        printf("%d", ans[i]);
    }
    printf("\n");
    return 0;
}
