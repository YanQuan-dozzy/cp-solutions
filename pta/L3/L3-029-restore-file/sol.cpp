#include <bits/stdc++.h>
using namespace std;

/*
 * L3-029 还原文件
 *
 * 未切碎的半张纸给出 n 个断口角点高度 a[0..n-1]；
 * 碎纸机里的每张纸条给出 k 个高度，对应 a 中一段连续子数组。
 *
 * 还原规则：
 *   - 第一张纸条从 a[0] 开始；
 *   - 相邻两张纸条共享一个角点，因此下一张的起点是 pos + k - 1；
 *   - 所有纸条恰好铺满 a[0..n-1]。
 *
 * 做法：
 *   1. 对 a 做双模滚动哈希，O(1) 查询任意区间哈希；
 *   2. DFS 回溯拼接，枚举未使用且与 a[pos..] 匹配的纸条；
 *   3. 题目保证唯一解，第一次走到末尾即为答案。
 *   哈希命中后再逐值校验，避免模冲突。
 */

static const long long MOD1 = 1000000007LL;
static const long long MOD2 = 1000000009LL;
static const long long BASE = 131;

int n, m;
vector<int> H;
vector<vector<int>> strips;
vector<pair<long long, long long>> stripHash;
vector<long long> pw1, pw2, pre1, pre2;
vector<char> used;
vector<int> ans;

pair<long long, long long> subHash(int l, int k) {
    long long h1 = ((pre1[l + k] - pre1[l] * pw1[k]) % MOD1 + MOD1) % MOD1;
    long long h2 = ((pre2[l + k] - pre2[l] * pw2[k]) % MOD2 + MOD2) % MOD2;
    return {h1, h2};
}

bool dfs(int pos, int cnt) {
    if (pos == n - 1) return cnt == m;   // 恰好铺满且纸条全部用完
    for (int j = 0; j < m; ++j) {
        if (used[j]) continue;
        int k = (int)strips[j].size();
        if (pos + k > n) continue;        // 越界
        if (stripHash[j] != subHash(pos, k)) continue;
        bool ok = true;                   // 防止哈希碰撞，逐点校验
        for (int i = 0; i < k; ++i)
            if (H[pos + i] != strips[j][i]) { ok = false; break; }
        if (!ok) continue;

        used[j] = 1;
        ans.push_back(j + 1);
        if (dfs(pos + k - 1, cnt + 1)) return true;  // 共享一个角点
        ans.pop_back();
        used[j] = 0;
    }
    return false;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    H.resize(n);
    for (int i = 0; i < n; ++i) scanf("%d", &H[i]);

    if (scanf("%d", &m) != 1) return 0;
    strips.resize(m);
    for (int i = 0; i < m; ++i) {
        int k;
        scanf("%d", &k);
        strips[i].resize(k);
        for (int j = 0; j < k; ++j) scanf("%d", &strips[i][j]);
    }

    pw1.assign(n + 1, 1);
    pw2.assign(n + 1, 1);
    for (int i = 1; i <= n; ++i) {
        pw1[i] = pw1[i - 1] * BASE % MOD1;
        pw2[i] = pw2[i - 1] * BASE % MOD2;
    }
    pre1.assign(n + 1, 0);
    pre2.assign(n + 1, 0);
    for (int i = 0; i < n; ++i) {
        pre1[i + 1] = (pre1[i] * BASE + H[i]) % MOD1;
        pre2[i + 1] = (pre2[i] * BASE + H[i]) % MOD2;
    }

    stripHash.resize(m);
    for (int j = 0; j < m; ++j) {
        long long h1 = 0, h2 = 0;
        for (int v : strips[j]) {
            h1 = (h1 * BASE + v) % MOD1;
            h2 = (h2 * BASE + v) % MOD2;
        }
        stripHash[j] = {h1, h2};
    }

    used.assign(m, 0);
    dfs(0, 0);

    for (int i = 0; i < (int)ans.size(); ++i) {
        if (i) printf(" ");
        printf("%d", ans[i]);
    }
    printf("\n");
    return 0;
}
