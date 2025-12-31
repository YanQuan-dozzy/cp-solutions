// 蓝桥杯 2023 国赛 C/C++ A 组 · G · 01 游戏
// N≤10 的 0/1 矩阵：每行每列 0/1 各半、行列均无三个连续相同、行列各自互异，
// 固定格子不可改，保证解唯一。按行回溯：先枚举行内合法（平衡、无三连、匹配固定格）
// 的位掩码作为该行候选；逐行放置时增量检查列平衡、列三连、行不重复，
// 最后再检查列互异。N 很小 + 剪枝即可通过。
#include <bits/stdc++.h>
using namespace std;

int N, half;
vector<string> grid;
vector<vector<int>> cand;          // 每行候选行掩码
vector<int> assigned;              // 已选行掩码
bool usedRow[1 << 10];

int colOnes[10];
int colLast[10][2];                // 该列上一行、上上行的 bit，-1 表示空
int colCnt[10];
int colMask[10];

bool matchRow(int r, int mask) {
    for (int c = 0; c < N; ++c) {
        char ch = grid[r][c];
        int b = (mask >> c) & 1;
        if (ch != '_' && ch - '0' != b) return false;
    }
    return true;
}

bool validRow(int mask) {
    int ones = 0;
    for (int c = 0; c < N; ++c) {
        int b = (mask >> c) & 1;
        ones += b;
        if (c >= 2 && ((mask >> (c - 2)) & 1) == b &&
            ((mask >> (c - 1)) & 1) == b)
            return false;
    }
    return ones == half;
}

bool dfs(int r) {
    if (r == N) {
        set<int> s;
        for (int c = 0; c < N; ++c) {
            if (s.count(colMask[c])) return false;
            s.insert(colMask[c]);
        }
        return true;
    }

    for (int mask : cand[r]) {
        if (usedRow[mask]) continue;

        int oldOnes[10], oldMask[10], oldCnt[10];
        int oldLast[10][2];
        for (int c = 0; c < N; ++c) {
            oldOnes[c] = colOnes[c];
            oldMask[c] = colMask[c];
            oldCnt[c] = colCnt[c];
            oldLast[c][0] = colLast[c][0];
            oldLast[c][1] = colLast[c][1];
        }

        bool ok = true;
        for (int c = 0; c < N; ++c) {
            int b = (mask >> c) & 1;
            colOnes[c] += b;
            if (colOnes[c] > half) { ok = false; break; }
            // 剩余行数要足够补齐到 half 个 1
            if (colOnes[c] + (N - r - 1) < half) { ok = false; break; }
            if (colCnt[c] >= 2 && colLast[c][0] == b && colLast[c][1] == b) {
                ok = false; break;
            }
            colLast[c][0] = colLast[c][1];
            colLast[c][1] = b;
            colCnt[c]++;
            colMask[c] |= b << r;
        }

        if (ok) {
            usedRow[mask] = true;
            assigned.push_back(mask);
            if (dfs(r + 1)) return true;
            assigned.pop_back();
            usedRow[mask] = false;
        }

        for (int c = 0; c < N; ++c) {
            colOnes[c] = oldOnes[c];
            colMask[c] = oldMask[c];
            colCnt[c] = oldCnt[c];
            colLast[c][0] = oldLast[c][0];
            colLast[c][1] = oldLast[c][1];
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N;
    half = N / 2;
    grid.resize(N);
    for (auto &s : grid) cin >> s;

    cand.resize(N);
    for (int r = 0; r < N; ++r) {
        for (int mask = 0; mask < (1 << N); ++mask) {
            if (validRow(mask) && matchRow(r, mask)) cand[r].push_back(mask);
        }
    }

    for (int c = 0; c < N; ++c) {
        colOnes[c] = 0;
        colCnt[c] = 0;
        colMask[c] = 0;
        colLast[c][0] = colLast[c][1] = -1;
    }

    dfs(0);

    for (int r = 0; r < N; ++r) {
        for (int c = 0; c < N; ++c) {
            cout << ((assigned[r] >> c) & 1);
        }
        cout << "\n";
    }
    return 0;
}
