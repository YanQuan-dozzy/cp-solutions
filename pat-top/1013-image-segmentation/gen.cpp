// Random test generator (fixed): wraps around on a torus using proper non-negative modulo
// so every vertex id is always within [0, nv).  8-neighbour grid => degree <= 8.
#include <bits/stdc++.h>
using namespace std;
int main(int argc, char **argv) {
    unsigned seed = argc > 1 ? (unsigned)atoi(argv[1]) : 1u;
    mt19937 rng(seed);
    int rows = 1 + rng() % 12, cols = 1 + rng() % 12;      // up to 144 vertices
    int nv = rows * cols;
    int c = 1 + rng() % 1000;
    set<array<int,3>> es;  // (min,max,w) dedup
    auto mod = [](int a, int m){ int r = a % m; return r < 0 ? r + m : r; };
    auto id = [&](int r, int cc){ return mod(r, rows) * cols + mod(cc, cols); };
    // 4 "forward" directions on the grid give each vertex exactly 8 distinct neighbours
    // except when rows or cols is tiny (then fewer, which is still <= 8 and legal).
    const int dr[4] = {0, 1, 1, 1}, dc[4] = {1, -1, 0, 1};
    for (int r = 0; r < rows; ++r)
        for (int cc = 0; cc < cols; ++cc) {
            int u = id(r, cc);
            for (int k = 0; k < 4; ++k) {
                int v = id(r + dr[k], cc + dc[k]);
                if (u == v) continue;
                int a = min(u, v), b = max(u, v);
                es.insert({a, b, 1 + (int)(rng() % 1000)});
            }
        }
    vector<array<int,3>> E(es.begin(), es.end());
    shuffle(E.begin(), E.end(), rng);
    printf("%d %d %d\n", nv, (int)E.size(), c);
    for (auto &e : E) {
        if (rng() & 1) printf("%d %d %d\n", e[0], e[1], e[2]);
        else           printf("%d %d %d\n", e[1], e[0], e[2]);
    }
    return 0;
}
