#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 1019: 枚举所有「大小 ≤ K 的连通障碍集」，洪水填充判洞数与动物分布 */

typedef unsigned long long ull;

static int N, M, K, H, cells;
static ull nb[40];
static ull fullMask, animalMask;
static char animal[40];
static long long answer = 0;

/* 简单哈希集合（开放寻址） */
#define HSIZE (1u << 22)
static ull hkey[HSIZE];
static char hused[HSIZE];

static int hInsert(ull v) {
    ull h = v * 0x9e3779b97f4a7c15ULL;
    unsigned i = (unsigned)(h ^ (h >> 32)) & (HSIZE - 1);
    while (hused[i]) {
        if (hkey[i] == v) return 0;
        i = (i + 1) & (HSIZE - 1);
    }
    hused[i] = 1;
    hkey[i] = v;
    return 1;
}

static ull flood(ull seed, ull open, ull* region) {
    *region = seed;
    ull front = seed;
    while (front) {
        ull nxt = 0, t = front;
        while (t) {
            int c = __builtin_ctzll(t);
            t &= t - 1;
            nxt |= nb[c];
        }
        nxt &= open & ~(*region);
        if (!nxt) break;
        *region |= nxt;
        front = nxt;
    }
    return *region;
}

static int evaluate(ull mask) {
    ull open = fullMask & ~mask;
    if (!open) return 0;

    ull visited = 0;
    int holes = 0;
    while (1) {
        ull rem = open & ~visited;
        if (!rem) break;
        ull reg;
        flood(1ULL << __builtin_ctzll(rem), open, &reg);
        visited |= reg;

        int touchBorder = 0;
        ull t = reg;
        while (t) {
            int id = __builtin_ctzll(t);
            t &= t - 1;
            int r = id / M, c = id % M;
            if (r == 0 || c == 0 || r == N - 1 || c == M - 1) { touchBorder = 1; break; }
        }
        if (!touchBorder) ++holes;
        if (__builtin_popcountll(reg & animalMask) > 1) return 0;
    }
    return holes == H;
}

int main(void) {
    if (scanf("%d %d %d %d", &N, &M, &K, &H) != 4) return 0;
    cells = N * M;
    memset(nb, 0, sizeof nb);
    memset(animal, 0, sizeof animal);
    for (int r = 0; r < N; ++r)
        for (int c = 0; c < M; ++c) {
            int id = r * M + c;
            if (r) nb[id] |= 1ULL << ((r - 1) * M + c);
            if (r + 1 < N) nb[id] |= 1ULL << ((r + 1) * M + c);
            if (c) nb[id] |= 1ULL << (r * M + c - 1);
            if (c + 1 < M) nb[id] |= 1ULL << (r * M + c + 1);
        }
    fullMask = (cells == 64) ? ~0ULL : ((1ULL << cells) - 1);

    for (int r = 0; r < N; ++r) {
        char buf[16];
        scanf("%s", buf);
        for (int c = 0; c < M; ++c)
            if (buf[c] == 'O') {
                animal[r * M + c] = 1;
                animalMask |= 1ULL << (r * M + c);
            }
    }

    memset(hused, 0, sizeof hused);
    static ull stk[1 << 20];
    int top = 0;
    for (int s = 0; s < cells; ++s) {
        if ((animalMask >> s) & 1) continue;
        ull m = 1ULL << s;
        if (hInsert(m)) stk[top++] = m;
    }
    while (top) {
        ull m = stk[--top];

        int sz = __builtin_popcountll(m);
        if (sz == K) {
            if (evaluate(m)) ++answer;
            continue;
        }
        ull frontier = 0, t = m;
        while (t) {
            int c = __builtin_ctzll(t);
            t &= t - 1;
            frontier |= nb[c];
        }
        frontier &= fullMask & ~m & ~animalMask;
        while (frontier) {
            int c = __builtin_ctzll(frontier);
            frontier &= frontier - 1;
            ull nm = m | (1ULL << c);
            if (hInsert(nm)) stk[top++] = nm;
        }
    }

    printf("%lld\n", answer);
    return 0;
}
