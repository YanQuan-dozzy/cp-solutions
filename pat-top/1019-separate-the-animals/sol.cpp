#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

int N, M, K, H, cells;
vector<ull> nb;
ull fullMask = 0, animalMask = 0;
vector<char> animal;
long long answer = 0;

static inline ull flood(ull seed, ull open, ull& region) {
    region = seed;
    ull front = seed;
    while (front) {
        ull nxt = 0, t = front;
        while (t) { int c = __builtin_ctzll(t); t &= t - 1; nxt |= nb[c]; }
        nxt &= open & ~region;
        if (!nxt) break;
        region |= nxt;
        front = nxt;
    }
    return region;
}

bool evaluate(ull mask) {
    ull open = fullMask & ~mask;
    if (!open) return false;

    vector<ull> regions;

    // 与边界连通的开放格 = 外部无限区域
    ull outside = 0;
    for (int r = 0; r < N; ++r)
        for (int c = 0; c < M; ++c) {
            if (!(r == 0 || c == 0 || r == N - 1 || c == M - 1)) continue;
            int id = r * M + c;
            if (((open >> id) & 1) && !((outside >> id) & 1)) {
                ull reg;
                flood(1ull << id, open, reg);
                outside |= reg;
            }
        }

    ull visited = outside;
    int holes = 0;
    while (true) {
        ull rem = open & ~visited;
        if (!rem) break;
        ull reg;
        flood(1ull << __builtin_ctzll(rem), open, reg);
        visited |= reg;
        regions.push_back(reg);
        ++holes;
    }
    if (holes != H) return false;

    if (__builtin_popcountll(outside & animalMask) > 1) return false;
    for (ull reg : regions)
        if (__builtin_popcountll(reg & animalMask) > 1) return false;
    return true;
}

int main() {
    if (scanf("%d %d %d %d", &N, &M, &K, &H) != 4) return 0;
    cells = N * M;
    nb.assign(cells, 0);
    animal.assign(cells, 0);
    for (int r = 0; r < N; ++r)
        for (int c = 0; c < M; ++c) {
            int id = r * M + c;
            if (r) nb[id] |= 1ull << ((r - 1) * M + c);
            if (r + 1 < N) nb[id] |= 1ull << ((r + 1) * M + c);
            if (c) nb[id] |= 1ull << (r * M + c - 1);
            if (c + 1 < M) nb[id] |= 1ull << (r * M + c + 1);
        }
    fullMask = (1ull << cells) - 1;

    for (int r = 0; r < N; ++r) {
        char buf[16];
        scanf("%s", buf);
        for (int c = 0; c < M; ++c)
            if (buf[c] == 'O') { animal[r * M + c] = 1; animalMask |= 1ull << (r * M + c); }
    }

    // 枚举所有「大小 ≤ K 的连通格集」：按掩码去重，每个集合只向下扩展一次
    unordered_set<ull> vis;
    vis.reserve(1 << 20);
    vector<ull> stk;
    for (int s = 0; s < cells; ++s) {
        if ((animalMask >> s) & 1) continue;          // 障碍不能压在动物格上
        ull m = 1ull << s;
        if (vis.insert(m).second) stk.push_back(m);
    }
    while (!stk.empty()) {
        ull m = stk.back();
        stk.pop_back();

        int sz = __builtin_popcountll(m);
        if (sz == K) {
            if (evaluate(m)) ++answer;
            continue;
        }
        ull frontier = 0, t = m;
        while (t) { int c = __builtin_ctzll(t); t &= t - 1; frontier |= nb[c]; }
        frontier &= fullMask & ~m & ~animalMask;
        while (frontier) {
            int c = __builtin_ctzll(frontier);
            frontier &= frontier - 1;
            ull nm = m | (1ull << c);
            if (vis.insert(nm).second) stk.push_back(nm);
        }
    }

    printf("%lld\n", answer);
    return 0;
}
