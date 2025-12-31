// 蓝桥杯 2026 省赛 C/C++ B 组 · G · 理想温度
//
// 题意：选一段连续区间 [l, r] 与整数 k，把区间内所有 A_i 加上 k，使 A_i == B_i 的位置数最多。
// 做法：令 c_i = B_i - A_i。区间外只有当 c_i = 0 时才算命中，设 0 的个数为 Z；
//       区间内取 k 后命中的是「c_i == k」的位置。于是答案 = Z + max(0, max_k max_{[l,r]} (#k - #0))。
//       对每个出现过的非零值 k，把它的所有位置拿出来，相邻两个位置之间夹着的 0 算作代价，
//       在压缩序列上做 Kadane（cur = max(1, cur + 1 - gap)）即得该值的最优增益。
// 复杂度：O(N log N)（用 map 分组）。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<long long> a(n), b(n);
    for (int i = 0; i < n; ++i) scanf("%lld", &a[i]);
    for (int i = 0; i < n; ++i) scanf("%lld", &b[i]);

    vector<int> preZero(n + 1, 0);
    vector<long long> c(n);
    map<long long, vector<int>> pos;  // 值 -> 出现位置
    long long zeros = 0;
    for (int i = 0; i < n; ++i) {
        c[i] = b[i] - a[i];
        preZero[i + 1] = preZero[i] + (c[i] == 0);
        if (c[i] == 0)
            ++zeros;
        else
            pos[c[i]].push_back(i);
    }

    long long gain = 0;
    for (auto &kv : pos) {
        const vector<int> &v = kv.second;
        long long cur = 1, best = 1;  // 至少可以只覆盖单个 k 位置，增益 1
        for (size_t j = 1; j < v.size(); ++j) {
            // 严格夹在两个 k 位置之间的 0 会从命中数里扣掉，必须一起框进区间
            long long gap = preZero[v[j]] - preZero[v[j - 1] + 1];
            cur = max(1LL, cur + 1 - gap);
            best = max(best, cur);
        }
        gain = max(gain, best);
    }
    printf("%lld\n", zeros + gain);
    return 0;
}
