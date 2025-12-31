#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

/* 1012 Greedy Snake：状态 = (蛇头, 蛇身掩码) 的记忆化搜索。
   内部格子最多 13x13 = 169 个，蛇身用 3 个 64 位字（192 位）存，
   蛇头编码进第 3 个字的高位。哈希表用开放寻址 + 代数戳免清表。 */

typedef unsigned long long ull;

static int N, K;
static char blocked[15][15];
static int totalFruit;
static int W;

static const int DR[4] = {-1, 1, 0, 0};
static const int DC[4] = {0, 0, -1, 1};

#define TB_BITS 17
#define TB_SIZE (1u << TB_BITS)
#define TB_MASK (TB_SIZE - 1)

static ull tabKey[TB_SIZE][3];
static int tabVal[TB_SIZE];
static int tabGen[TB_SIZE];
static int curGen = 0;

static ull mix(ull x) {
    x ^= x >> 33; x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33; x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

static void newGeneration(void) {
    if (++curGen <= 0) {
        memset(tabGen, 0, sizeof tabGen);
        curGen = 1;
    }
}

static int idOf(int r, int c) { return (r - 1) * W + (c - 1); }

static int dfs(int hr, int hc, const ull body[3], int eaten) {
    ull key[3] = {body[0], body[1], body[2] | ((ull)idOf(hr, hc) << 40)};
    size_t h = mix(key[0] ^ mix(key[1] ^ mix(key[2]))) & TB_MASK;
    for (;;) {
        if (tabGen[h] != curGen) break;
        if (tabKey[h][0] == key[0] && tabKey[h][1] == key[1] && tabKey[h][2] == key[2])
            return tabVal[h];
        h = (h + 1) & TB_MASK;
    }

    int best = eaten;
    for (int d = 0; d < 4; ++d) {
        int nr = hr + DR[d], nc = hc + DC[d];
        if (blocked[nr][nc]) continue;
        int id = idOf(nr, nc);
        if ((body[id >> 6] >> (id & 63)) & 1ULL) continue;

        ull nb[3] = {body[0], body[1], body[2]};
        int cr = nr, cc = nc, gained = 0;
        while (!blocked[cr][cc]) {
            int t = idOf(cr, cc);
            if ((nb[t >> 6] >> (t & 63)) & 1ULL) break;
            nb[t >> 6] |= 1ULL << (t & 63);
            ++gained;
            cr += DR[d];
            cc += DC[d];
        }
        int r = dfs(cr - DR[d], cc - DC[d], nb, eaten + gained);
        if (r > best) best = r;
    }

    h = mix(key[0] ^ mix(key[1] ^ mix(key[2]))) & TB_MASK;
    for (;;) {
        if (tabGen[h] != curGen ||
            (tabKey[h][0] == key[0] && tabKey[h][1] == key[1] && tabKey[h][2] == key[2])) {
            tabGen[h] = curGen;
            tabKey[h][0] = key[0]; tabKey[h][1] = key[1]; tabKey[h][2] = key[2];
            tabVal[h] = best;
            break;
        }
        h = (h + 1) & TB_MASK;
    }
    return best;
}

int main(void) {
    if (scanf("%d %d", &N, &K) != 2) return 0;
    W = N - 2;
    for (int i = 0; i < N; ++i) {
        blocked[0][i] = blocked[N - 1][i] = 1;
        blocked[i][0] = blocked[i][N - 1] = 1;
    }
    for (int i = 0; i < K; ++i) {
        int x, y;
        scanf("%d %d", &x, &y);
        blocked[x - 1][y - 1] = 1;
    }
    totalFruit = 0;
    for (int r = 1; r < N - 1; ++r)
        for (int c = 1; c < N - 1; ++c)
            if (!blocked[r][c]) ++totalFruit;

    int left1 = INT_MAX, ways1 = 0;
    for (int r = 1; r < N - 1; ++r)
        for (int c = 1; c < N - 1; ++c) {
            if (blocked[r][c]) continue;
            newGeneration();
            ull body[3] = {0, 0, 0};
            int t = idOf(r, c);
            body[t >> 6] |= 1ULL << (t & 63);
            int left = totalFruit - dfs(r, c, body, 1);
            if (left < left1) { left1 = left; ways1 = 1; }
            else if (left == left1) ++ways1;
        }
    printf("%d %d\n", left1, ways1);

    int best2 = INT_MAX, ways2 = 0;
    for (int r = 1; r < N - 1; ++r)
        for (int c = 1; c < N - 1; ++c) {
            if (blocked[r][c]) continue;
            blocked[r][c] = 1;
            --totalFruit;
            int bl = INT_MAX;
            for (int sr = 1; sr < N - 1 && bl > 0; ++sr)
                for (int sc = 1; sc < N - 1 && bl > 0; ++sc) {
                    if (blocked[sr][sc]) continue;
                    newGeneration();
                    ull body[3] = {0, 0, 0};
                    int t = idOf(sr, sc);
                    body[t >> 6] |= 1ULL << (t & 63);
                    int left = totalFruit - dfs(sr, sc, body, 1);
                    if (left < bl) bl = left;
                }
            ++totalFruit;
            blocked[r][c] = 0;
            if (bl >= left1) continue;
            if (bl < best2) { best2 = bl; ways2 = 1; }
            else if (bl == best2) ++ways2;
        }

    if (best2 == INT_MAX) printf("-1\n");
    else printf("%d %d\n", best2, ways2);
    return 0;
}
