// 蓝桥杯 2025 省赛 C/C++ A 组 · B · 黑白棋
// 题意：6x6 棋盘，部分格子已填黑(1)/白(0)（题面配图，见下方 given 数组）。
//       要求填满后：每行每列黑白各 3 个；任何一行/列都不出现三连同色；
//       6 行互不相同、6 列互不相同（行不与列比较）。保证唯一解。
//       按从上到下、从左到右拼成长度 36 的 0/1 串输出。
// 做法：先枚举所有「3 个 1 + 无三连同色」的 6 位串作候选行（共 14 个），
//       再按行 DFS：行不能重复、必须与给定格子相容；列上维护每列 1 的个数 <= 3、
//       0 的个数 <= 3，且新填入的位不与上两行的同位构成三连。填满后校验列平衡与列互异。
// 复杂度：候选行 14 个、6 层，实际搜索量极小（秒出）。
// 答案：101001010011101100010110011001100110
#include <bits/stdc++.h>
using namespace std;

// -1 = 待填；1 = 黑；0 = 白。取自题面配图：
//   第 1 行 1 黑(1,1)、白(1,2)、白(1,4)；第 2 行 白(2,4)；
//   第 3 行 白(3,5)、白(3,6)；第 5 行 黑(5,3)、黑(5,6)；第 6 行 白(6,2)、黑(6,5)
static int given[6][6] = {
    { 1,  0, -1,  0, -1, -1},
    {-1, -1, -1,  0, -1, -1},
    {-1, -1, -1, -1,  0,  0},
    {-1, -1, -1, -1, -1, -1},
    {-1, -1,  1, -1, -1,  1},
    {-1,  0, -1, -1,  1, -1}
};

static inline int bit(int mask, int c) { return (mask >> (5 - c)) & 1; }  // c = 0..5 为列

int cand[64], cn = 0;
int board[6];
int colOne[6];
long long solCnt = 0;
string answer;

static bool rowsFinishOk() {
    // 6 列各自 3 个 1、3 个 0，且列互不相同
    int cm[6] = {0};
    for (int c = 0; c < 6; ++c) {
        if (colOne[c] != 3) return false;
        int m = 0;
        for (int r = 0; r < 6; ++r) m = (m << 1) | bit(board[r], c);
        cm[c] = m;
    }
    for (int i = 0; i < 6; ++i)
        for (int j = i + 1; j < 6; ++j)
            if (cm[i] == cm[j]) return false;
    return true;
}

static void dfs(int r) {
    if (r == 6) {
        if (!rowsFinishOk()) return;
        ++solCnt;
        if (answer.empty()) {
            string s;
            for (int i = 0; i < 6; ++i)
                for (int c = 0; c < 6; ++c) s += char('0' + bit(board[i], c));
            answer = s;
        }
        return;
    }
    for (int k = 0; k < cn; ++k) {
        int m = cand[k];
        bool ok = true;
        for (int i = 0; i < r && ok; ++i)          // 行互不相同
            if (board[i] == m) ok = false;
        for (int c = 0; c < 6 && ok; ++c) {        // 与给定格子相容
            int v = given[r][c];
            if (v != -1 && bit(m, c) != v) ok = false;
        }
        for (int c = 0; c < 6 && ok; ++c) {        // 列上 1 的个数上限
            int nc = colOne[c] + bit(m, c);
            if (nc > 3 || r + 1 - nc > 3) ok = false;
        }
        for (int c = 0; c < 6 && ok; ++c)          // 竖向不出现三连同色
            if (r >= 2 && bit(board[r - 1], c) == bit(board[r - 2], c) &&
                bit(board[r - 2], c) == bit(m, c))
                ok = false;
        if (!ok) continue;
        board[r] = m;
        for (int c = 0; c < 6; ++c) colOne[c] += bit(m, c);
        dfs(r + 1);
        for (int c = 0; c < 6; ++c) colOne[c] -= bit(m, c);
    }
}

int main() {
    for (int m = 0; m < 64; ++m) {
        if (__builtin_popcount(m) != 3) continue;
        bool ok = true;
        for (int c = 0; c + 2 < 6; ++c)
            if (bit(m, c) == bit(m, c + 1) && bit(m, c + 1) == bit(m, c + 2)) ok = false;
        if (ok) cand[cn++] = m;
    }
    dfs(0);
    if (solCnt != 1) fprintf(stderr, "solutions = %lld\n", solCnt);  // 题面保证唯一解
    puts(answer.c_str());
    return 0;
}
