// 蓝桥杯 2024 省赛 第二场 C/C++ B 组 · D · 前缀总分
//
// 题意：V = Σ_{i<j} lcp(s_i,s_j)；可以选一个字符串改掉其中一个字符，求改后 V 的最大值。
// 做法：只有被改的那个字符串 i 与别人的 lcp 会变，其余两两 lcp 不变。预先求出 L[i][j]=lcp(s_i,s_j)
//   以及"跨过唯一不匹配位置之后"的 lcp 续段 M[i][j]。枚举 (i, 改动位置 t, 新字符 c)：
//   前缀长 t 的部分不变，只需把 s_i 换成新串后对各 j 的 lcp 累加——
//   L[i][j] < t 时贡献不变；L[i][j] >= t 时，若 s_j[t] != c 贡献为 t，否则为 t+1 加上续段。
//   把 26 种字符的贡献按"收益"分组求和，每个 (i,t) 只扫一遍 j。取最大值。
// 复杂度：O(n²·maxlen·26 常量) ≈ 8e6（n,|s| <= 200）。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<string> s(n);
    for (int i = 0; i < n; ++i) {
        char buf[305];
        if (scanf("%s", buf) != 1) return 0;
        s[i] = buf;
    }
    vector<vector<int>> L(n, vector<int>(n, 0));   // 普通 lcp
    vector<vector<int>> M(n, vector<int>(n, 0));   // 跳过首个不匹配位置后的续段 lcp
    long long V = 0;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j) {
            int li = (int)s[i].size(), lj = (int)s[j].size();
            int k = 0;
            while (k < li && k < lj && s[i][k] == s[j][k]) ++k;
            L[i][j] = L[j][i] = k;
            V += k;
            int p = k + 1, mm = 0;
            while (p < li && p < lj && s[i][p] == s[j][p]) { ++p; ++mm; }
            M[i][j] = M[j][i] = mm;
        }

    long long ans = V;                             // 允许"改了等于没改"（选 c == s_i[t]）时也是 V
    for (int i = 0; i < n; ++i) {
        int li = (int)s[i].size();
        long long Si = 0;                           // Σ_{j≠i} L[i][j]
        for (int j = 0; j < n; ++j) if (j != i) Si += L[i][j];
        for (int t = 0; t < li; ++t) {
            long long base = 0;                     // 用"与 s_j[t] 不同的字符"时的总 lcp
            long long bonus[26] = {0};              // 取该字符时相对 base 多出来的收益
            for (int j = 0; j < n; ++j) {
                if (j == i) continue;
                int l = L[i][j];
                // 前 t 位就分出胜负，或 s_j 已在第 t 位之前结束：改第 t 位都不影响这组 lcp
                if (l < t || (int)s[j].size() <= t) { base += l; continue; }
                base += t;
                int c = s[j][t] - 'a';
                long long nw = (l >= t + 1) ? (long long)l : (long long)t + 1 + M[i][j];
                bonus[c] += nw - t;
            }
            long long best = 0;
            for (int c = 0; c < 26; ++c) best = max(best, bonus[c]);
            ans = max(ans, V - Si + base + best);
        }
    }
    printf("%lld\n", ans);
    return 0;
}
