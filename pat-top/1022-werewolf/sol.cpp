#include <bits/stdc++.h>
using namespace std;

int N, M, L;
vector<int> stmt;            // 带符号：>0 指认人类，<0 指认狼人
vector<int> a_, b_, c_;
int B = 0;
const int OFF = 10005, BWID = 2 * OFF + 1;

vector<bitset<20011>> g[101];   // g[i][k]: 用前 i 个人选 k 个狼的 c 之和
vector<int> chosen;
bool found = false;

// 检查狼人选择是否合法：恰好 L 个说谎者（由等式保证），且狼人里至少一个说谎、至少一个没说谎
bool okSet(const vector<int>& W) {
    static vector<char> isWolf;
    isWolf.assign(N + 1, 0);
    for (int w : W) isWolf[w] = 1;
    int liarWolf = 0;
    for (int w : W) {
        int t = abs(stmt[w]);
        bool claimWolf = stmt[w] < 0;
        bool truth = ((isWolf[t] == 1) == claimWolf);
        if (!truth) ++liarWolf;
    }
    return liarWolf >= 1 && liarWolf <= M - 1;
}

void dfs(int v, int k, int target, vector<int>& W) {   // 从大到小决定 v 是否选
    if (found) return;
    if (k == 0) {
        if (target == 0 && okSet(W)) { found = true; chosen = W; }
        return;
    }
    if (v == 0) return;
    // 选 v
    int nt = target - c_[v];
    if (nt + OFF >= 0 && nt + OFF < BWID && g[v - 1][k - 1].test(nt + OFF)) {
        W.push_back(v);
        dfs(v - 1, k - 1, nt, W);
        W.pop_back();
        if (found) return;
    }
    // 不选 v
    if (target + OFF >= 0 && target + OFF < BWID && g[v - 1][k].test(target + OFF))
        dfs(v - 1, k, target, W);
}

int main() {
    if (scanf("%d %d %d", &N, &M, &L) != 3) return 0;
    stmt.assign(N + 1, 0);
    for (int i = 1; i <= N; ++i) scanf("%d", &stmt[i]);

    a_.assign(N + 1, 0); b_.assign(N + 1, 0); c_.assign(N + 1, 0);
    for (int i = 1; i <= N; ++i) {
        int t = abs(stmt[i]);
        if (stmt[i] > 0) ++a_[t];       // “t 是人”，t 真是人时为真
        else ++b_[t];                   // “t 是狼”，t 是人时为假
    }
    for (int v = 1; v <= N; ++v) {
        c_[v] = a_[v] - b_[v];
        B += b_[v];
    }

    int target = L - B;
    for (int i = 0; i <= N; ++i) g[i].assign(M + 1, bitset<20011>());
    g[0][0].set(OFF);
    for (int i = 1; i <= N; ++i) {
        for (int k = 0; k <= M; ++k) g[i][k] = g[i - 1][k];
        for (int k = 1; k <= M; ++k) {
            if (c_[i] >= 0) g[i][k] |= (g[i - 1][k - 1] << c_[i]);
            else g[i][k] |= (g[i - 1][k - 1] >> (-c_[i]));
        }
    }

    if (target + OFF < 0 || target + OFF >= BWID || !g[N][M].test(target + OFF)) {
        printf("No Solution\n");
        return 0;
    }
    vector<int> W;
    dfs(N, M, target, W);
    if (!found) { printf("No Solution\n"); return 0; }

    for (size_t i = 0; i < chosen.size(); ++i) printf(i ? " %d" : "%d", chosen[i]);
    printf("\n");
    return 0;
}
