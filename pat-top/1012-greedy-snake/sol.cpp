#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

int N, K;
bool blocked[15][15];
int totalFruit;
int W;                       // 内部格子的列数（N-2）

const int DR[4] = {-1, 1, 0, 0};
const int DC[4] = {0, 0, -1, 1};

// 状态 = (蛇头, 蛇身掩码)。边界格子永远是障碍，所以蛇身只可能出现在内部格子，
// 编号 id = (r-1)*W + (c-1) <= 168，用 3 个 64 位字（192 位）就够，
// 蛇头塞进多余的高位里。
struct Slot { ull k[3]; int val; int gen; };
static vector<Slot> tab;
static size_t maskTab;
static int curGen = 0;

static inline ull mix(ull x) {
    x ^= x >> 33; x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33; x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

static void initTable(int bits) {
    tab.assign((size_t)1 << bits, Slot{{0, 0, 0}, 0, 0});
    maskTab = ((size_t)1 << bits) - 1;
    curGen = 0;
}

static inline void newGeneration() {
    if (++curGen == INT_MAX) {
        for (auto& s : tab) s.gen = 0;
        curGen = 1;
    }
}

static inline int idOf(int r, int c) { return (r - 1) * W + (c - 1); }

int dfs(int hr, int hc, ull* body, int eaten) {
    ull key[3] = {body[0], body[1], body[2] | ((ull)idOf(hr, hc) << 40)};
    size_t h = mix(key[0] ^ mix(key[1] ^ mix(key[2]))) & maskTab;
    while (true) {
        Slot& s = tab[h];
        if (s.gen != curGen) break;
        if (s.k[0] == key[0] && s.k[1] == key[1] && s.k[2] == key[2]) return s.val;
        h = (h + 1) & maskTab;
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

    // 写回（可能已被递归插入过，重新探测一次）
    h = mix(key[0] ^ mix(key[1] ^ mix(key[2]))) & maskTab;
    while (true) {
        Slot& s = tab[h];
        if (s.gen != curGen || (s.k[0] == key[0] && s.k[1] == key[1] && s.k[2] == key[2])) {
            s.gen = curGen;
            s.k[0] = key[0]; s.k[1] = key[1]; s.k[2] = key[2];
            s.val = best;
            break;
        }
        h = (h + 1) & maskTab;
    }
    return best;
}

int main() {
    if (scanf("%d %d", &N, &K) != 2) return 0;
    W = N - 2;
    for (int i = 0; i < N; ++i) {
        blocked[0][i] = blocked[N - 1][i] = true;
        blocked[i][0] = blocked[i][N - 1] = true;
    }
    for (int i = 0; i < K; ++i) {
        int x, y;
        scanf("%d %d", &x, &y);
        blocked[x - 1][y - 1] = true;
    }
    totalFruit = 0;
    for (int r = 1; r < N - 1; ++r)
        for (int c = 1; c < N - 1; ++c)
            if (!blocked[r][c]) ++totalFruit;

    initTable(16);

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
            blocked[r][c] = true;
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
            blocked[r][c] = false;
            if (bl >= left1) continue;
            if (bl < best2) { best2 = bl; ways2 = 1; }
            else if (bl == best2) ++ways2;
        }

    if (best2 == INT_MAX) printf("-1\n");
    else printf("%d %d\n", best2, ways2);
    return 0;
}
