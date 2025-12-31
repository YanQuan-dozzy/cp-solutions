// 暴力验证: 枚举 n<=10 的所有二叉树形态, 再枚举全部红黑染色方案,
// 检查 5 条性质后计数。与 DP 正解逐点对比。
#include <bits/stdc++.h>
using namespace std;

struct Shape { int n; vector<array<int,2>> ch; }; // ch[i]={left,right}, -1=NULL

vector<Shape> gen(int n) {
    if (n == 0) return {Shape{0, {}}};
    vector<Shape> res;
    for (int k = 0; k < n; ++k) {
        auto Ls = gen(k);
        auto Rs = gen(n - 1 - k);
        for (auto &L : Ls) for (auto &R : Rs) {
            Shape s; s.n = n; s.ch.assign(n, {-1, -1});
            for (int i = 0; i < k; ++i)
                for (int d = 0; d < 2; ++d)
                    if (L.ch[i][d] != -1) s.ch[1 + i][d] = 1 + L.ch[i][d];
            for (int i = 0; i < n - 1 - k; ++i)
                for (int d = 0; d < 2; ++d)
                    if (R.ch[i][d] != -1) s.ch[1 + k + i][d] = 1 + k + R.ch[i][d];
            if (k > 0) s.ch[0][0] = 1;
            if (n - 1 - k > 0) s.ch[0][1] = 1 + k;
            res.push_back(move(s));
        }
    }
    return res;
}

static vector<array<int,2>> ch;
static vector<int> col;   // 0=黑 1=红
static int refB; static bool okp;
void checkPaths(int v, int b) {
    if (!okp) return;
    if (v == -1) { if (refB < 0) refB = b; else if (refB != b) okp = false; return; }
    checkPaths(ch[v][0], b + (col[v] == 0));
    checkPaths(ch[v][1], b + (col[v] == 0));
}

long long countColorings(const Shape& s) {
    ch = s.ch;
    long long cnt = 0;
    col.assign(s.n, 0);
    col[0] = 0; // 性质2: 根必黑
    int m = s.n - 1;
    for (int mask = 0; mask < (1 << m); ++mask) {
        for (int i = 0; i < m; ++i) col[1 + i] = (mask >> i) & 1;
        bool valid = true;
        for (int v = 0; v < s.n && valid; ++v)
            if (col[v] == 1) // 性质4: 红结点的孩子必须是黑(可为 NULL)
                for (int d = 0; d < 2; ++d)
                    if (ch[v][d] != -1 && col[ch[v][d]] != 0) { valid = false; break; }
        if (!valid) continue;
        refB = -1; okp = true;
        checkPaths(0, 0); // 性质5: 所有根到 NULL 路径黑结点数相同
        if (okp) ++cnt;
    }
    return cnt;
}

int main() {
    for (int n = 1; n <= 10; ++n) {
        long long total = 0;
        for (auto &s : gen(n)) total += countColorings(s);
        printf("n=%2d brute=%lld\n", n, total);
    }
    return 0;
}
