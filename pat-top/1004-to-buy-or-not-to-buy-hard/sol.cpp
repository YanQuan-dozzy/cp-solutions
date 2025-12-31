#include <bits/stdc++.h>
using namespace std;

static const int C = 62;            // 0-9:0..9  a-z:10..35  A-Z:36..61
static inline int idOf(char ch) {
    if (ch >= '0' && ch <= '9') return ch - '0';
    if (ch >= 'a' && ch <= 'z') return 10 + ch - 'a';
    return 36 + ch - 'A';
}

int need[C], have[C];
int n, bestv = INT_MAX;
vector<array<int, C>> cnts;         // 每串的颜色计数（超过需求的截断）
vector<int> lenv;
vector<char> banned;                // 已买过，不能重复买
double unitLB[C];                   // 颜色 c 的"每颗珠子最低单价"

inline int deficit() {
    int d = 0;
    for (int c = 0; c < C; ++c) if (have[c] < need[c]) d += need[c] - have[c];
    return d;
}

void dfs(int cost) {
    if (cost >= bestv) return;                  // 代价剪枝
    int d = deficit();
    if (d == 0) { bestv = cost; return; }

    double lb = cost + d;                       // 下界：还缺 d 颗
    for (int c = 0; c < C; ++c) {
        int df = need[c] - have[c];
        if (df > 0) lb = max(lb, cost + df * unitLB[c]);
    }
    if (lb >= bestv) return;

    int color = -1, cand = INT_MAX;             // 最受约束的缺色
    for (int c = 0; c < C; ++c) {
        if (have[c] >= need[c]) continue;
        int tot = 0;
        for (int i = 0; i < n && tot < cand; ++i)
            if (!banned[i] && cnts[i][c]) ++tot;
        if (tot < cand) { cand = tot; color = c; if (!cand) break; }
    }
    if (!cand) return;

    for (int i = 0; i < n; ++i) {               // 枚举"含该颜色"的那一串
        if (banned[i] || !cnts[i][color]) continue;
        if (cost + lenv[i] >= bestv) continue;
        banned[i] = 1;
        for (int c = 0; c < C; ++c) have[c] += cnts[i][c];
        dfs(cost + lenv[i]);
        for (int c = 0; c < C; ++c) have[c] -= cnts[i][c];
        banned[i] = 0;
    }
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);

    string target; int N;
    if (!(cin >> target >> N)) return 0;
    for (char ch : target) need[idOf(ch)]++;

    vector<string> raw(N);
    for (auto& s : raw) cin >> s;

    int avail[C] = {0};
    for (auto& s : raw) for (char ch : s) avail[idOf(ch)]++;
    int missing = 0;
    for (int c = 0; c < C; ++c) if (avail[c] < need[c]) missing += need[c] - avail[c];
    if (missing) { cout << "No " << missing << '\n'; return 0; }

    cnts.clear(); lenv.clear();
    for (auto& s : raw) {
        array<int, C> v{};
        for (char ch : s) { int c = idOf(ch); if (v[c] < need[c]) ++v[c]; }
        bool any = false;
        for (int c = 0; c < C; ++c) if (v[c]) { any = true; break; }
        if (any) { cnts.push_back(v); lenv.push_back((int)s.size()); }
    }
    n = (int)cnts.size();
    banned.assign(n, 0);

    for (int c = 0; c < C; ++c) {
        unitLB[c] = 1e18;
        if (!need[c]) continue;
        for (int i = 0; i < n; ++i)
            if (cnts[i][c]) unitLB[c] = min(unitLB[c], (double)lenv[i] / cnts[i][c]);
        if (unitLB[c] > 1e17) unitLB[c] = 0;
    }

    {   // 贪心上界
        vector<int> ord(n);
        iota(ord.begin(), ord.end(), 0);
        sort(ord.begin(), ord.end(), [&](int a, int b) {
            long long sa = 0, sb = 0;
            for (int c = 0; c < C; ++c) { sa += cnts[a][c]; sb += cnts[b][c]; }
            return (double)sa / lenv[a] > (double)sb / lenv[b];
        });
        vector<char> used(n, 0);
        int cost = 0;
        memset(have, 0, sizeof have);
        for (bool improved = true; improved; ) {
            improved = false;
            for (int i : ord) {
                if (used[i]) continue;
                int before = deficit();
                for (int c = 0; c < C; ++c) have[c] += cnts[i][c];
                if (deficit() < before) { cost += lenv[i]; used[i] = 1; improved = true; }
                else for (int c = 0; c < C; ++c) have[c] -= cnts[i][c];
                if (!deficit()) break;
            }
        }
        if (!deficit()) bestv = cost;
        memset(have, 0, sizeof have);
    }

    dfs(0);
    cout << "Yes " << bestv - (int)target.size() << '\n';
}
