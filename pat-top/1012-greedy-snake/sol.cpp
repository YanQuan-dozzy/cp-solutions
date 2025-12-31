#include <bits/stdc++.h>
using namespace std;

int N, K;
bool blocked[15][15];
int totalFruit;

const int DR[4] = {-1, 1, 0, 0};
const int DC[4] = {0, 0, -1, 1};

struct Key {
    unsigned long long w[4];
    bool operator==(const Key& o) const {
        return w[0] == o.w[0] && w[1] == o.w[1] && w[2] == o.w[2] && w[3] == o.w[3];
    }
};
struct KeyHash {
    size_t operator()(const Key& k) const {
        unsigned long long h = 1469598103934665603ULL;
        for (int i = 0; i < 4; ++i) { h ^= k.w[i]; h *= 1099511628211ULL; h ^= h >> 29; }
        return (size_t)h;
    }
};

static inline void setBit(Key& k, int id) { k.w[id >> 6] |= 1ULL << (id & 63); }
static inline bool getBit(const Key& k, int id) { return (k.w[id >> 6] >> (id & 63)) & 1ULL; }

vector<unordered_map<Key, int, KeyHash>> memo;   // 按「头位置」分桶

// 最多还能吃到多少果子（含已经吃掉的 eaten）
int dfs(int hr, int hc, Key body, int eaten) {
    int hid = hr * N + hc;
    auto it = memo[hid].find(body);
    if (it != memo[hid].end()) return it->second;

    int best = eaten;                       // 四个方向都不能走时游戏结束
    for (int d = 0; d < 4; ++d) {
        int nr = hr + DR[d], nc = hc + DC[d];
        int nid = nr * N + nc;
        if (blocked[nr][nc] || getBit(body, nid)) continue;

        Key nb = body;
        int cr = nr, cc = nc, gained = 0;
        while (!blocked[cr][cc] && !getBit(nb, cr * N + cc)) {
            setBit(nb, cr * N + cc);
            ++gained;
            cr += DR[d];
            cc += DC[d];
        }
        int h2 = (cr - DR[d]) * N + (cc - DC[d]);
        best = max(best, dfs(h2 / N, h2 % N, nb, eaten + gained));
    }
    memo[hid][body] = best;
    return best;
}

int runAll(int& bestLeft, int& ways, bool improveOnly, int baseLeft) {
    bestLeft = INT_MAX; ways = 0;
    for (int r = 1; r < N - 1; ++r)
        for (int c = 1; c < N - 1; ++c) {
            if (blocked[r][c]) continue;
            for (auto& mp : memo) mp.clear();
            Key body{};
            setBit(body, r * N + c);
            int eaten = dfs(r, c, body, 1);
            int left = totalFruit - eaten;
            if (improveOnly && left >= baseLeft) continue;
            if (left < bestLeft) { bestLeft = left; ways = 1; }
            else if (left == bestLeft) ++ways;
        }
    return bestLeft;
}

int main() {
    scanf("%d %d", &N, &K);
    for (int i = 0; i < N; ++i) {
        blocked[0][i] = blocked[N - 1][i] = true;
        blocked[i][0] = blocked[i][N - 1] = true;
    }
    for (int i = 0; i < K; ++i) {
        int x, y;
        scanf("%d %d", &x, &y);
        blocked[x - 1][y - 1] = true;
    }
    memo.assign(N * N, {});
    totalFruit = 0;
    for (int r = 1; r < N - 1; ++r)
        for (int c = 1; c < N - 1; ++c)
            if (!blocked[r][c]) ++totalFruit;

    int left1, ways1;
    runAll(left1, ways1, false, INT_MAX);
    printf("%d %d\n", left1, ways1);

    // 再加一个障碍：只可能加在果子格上才有意义
    int best2 = INT_MAX, ways2 = 0;
    for (int r = 1; r < N - 1; ++r)
        for (int c = 1; c < N - 1; ++c) {
            if (blocked[r][c]) continue;
            blocked[r][c] = true;
            --totalFruit;
            int l, w;
            runAll(l, w, true, left1);
            totalFruit++;
            blocked[r][c] = false;
            if (l >= left1) continue;               // 这个位置放障碍没有改善
            if (l < best2) { best2 = l; ways2 = 1; }
            else if (l == best2) ++ways2;           // 同结果的不同放法
        }

    if (best2 == INT_MAX) printf("-1\n");
    else printf("%d %d\n", best2, ways2);
    return 0;
}
