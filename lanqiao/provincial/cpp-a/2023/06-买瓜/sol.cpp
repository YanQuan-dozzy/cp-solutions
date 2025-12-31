// 蓝桥杯 2023 省赛 C/C++ A 组 · F · 买瓜
// 题意：n <= 30 个瓜，重量 Ai；每个瓜三种选择——不买、整只买（得 Ai）、劈成两半买其中一半（得 Ai/2，计 1 次劈）。
//       求总重量恰为 m 时最少的劈瓜次数，做不到输出 -1。
// 做法：重量整体翻倍消掉小数，目标 T = 2m，每个瓜贡献 0 / 2Ai / Ai（劈），代价 0 / 0 / 1；
//       先按 gcd 约简（T 不是 gcd 的倍数直接无解），并丢掉 Ai > T 的无用瓜。
//       折半枚举 + 按「劈瓜次数」分层：把瓜分成两半，L[c] / R[c] 存「前半段 / 后半段恰好劈 c 个瓜」
//       时能凑出的所有重量（升序）。从小到大枚举答案 k，只需 c <= k 的层，对每对 cL + cR = k 用
//       双指针判是否存在和为 T 的一对，第一次成功即为最少劈瓜数。
//       生成时带精确剪枝：当前和 > T，或「当前和 + 剩余瓜全买」仍不足 T。
// 复杂度：最坏 O(3^(n/2) log 3^(n/2))（n = 30 时每半段 3^15 ≈ 1.4e7 个状态）；答案小时只用到少量层。
#include <bits/stdc++.h>
using namespace std;

int n, n1;          // n1：前半段瓜数；后半段有 n - n1 个
long long T;        // 目标总重量（已翻倍、已按 gcd 约简）
long long leftMax;  // 前半段全部整只买能凑出的最大重量
vector<long long> a, suf;  // suf[i] = 2*(a[i]+...+a[n-1])
vector<vector<unsigned int>> L, R;
vector<char> leftDone, rightDone;

// 前半段：恰好 need 次劈，把所有可行重量放进 out（suf 覆盖到末尾，剪枝精确）
static void genLeft(int i, int need, long long val, vector<unsigned int> &out) {
    if (val > T || val + suf[i] < T) return;
    if (need > n1 - i) return;
    if (i == n1) { out.push_back((unsigned int)val); return; }
    genLeft(i + 1, need, val, out);                       // 不买
    genLeft(i + 1, need, val + 2 * a[i], out);            // 整只买
    if (need) genLeft(i + 1, need - 1, val + a[i], out);  // 劈开买一半
}

// 后半段：suf[i] 只覆盖后半段，剪枝要补上前半段的最大贡献 leftMax
static void genRight(int i, int need, long long val, vector<unsigned int> &out) {
    if (val > T || val + suf[i] + leftMax < T) return;
    if (need > n - i) return;
    if (i == n) { out.push_back((unsigned int)val); return; }
    genRight(i + 1, need, val, out);
    genRight(i + 1, need, val + 2 * a[i], out);
    if (need) genRight(i + 1, need - 1, val + a[i], out);
}

// 两个升序表中是否存在和恰为 T 的一对
static bool twoSum(const vector<unsigned int> &x, const vector<unsigned int> &y) {
    if (x.empty() || y.empty()) return false;
    size_t i = 0;
    long long j = (long long)y.size() - 1;
    while (i < x.size() && j >= 0) {
        long long s = (long long)x[i] + y[j];
        if (s == T) return true;
        if (s < T) ++i;
        else --j;
    }
    return false;
}

int main() {
    long long m;
    if (scanf("%d%lld", &n, &m) != 2) return 0;
    vector<long long> raw(n);
    for (int i = 0; i < n; ++i) scanf("%lld", &raw[i]);
    T = 2 * m;

    long long g = 0;
    for (int i = 0; i < n; ++i) g = __gcd(g, raw[i]);
    if (g > 1) {
        if (T % g) { puts("-1"); return 0; }  // 能凑出的重量都是 g 的倍数
        for (int i = 0; i < n; ++i) raw[i] /= g;
        T /= g;
    }
    sort(raw.begin(), raw.end(), greater<long long>());
    long long tot = 0;
    for (long long x : raw)
        if (x <= T) { a.push_back(x); tot += x; }  // 单只最少贡献也是 Ai，超过 T 的瓜一定用不上
    n = (int)a.size();
    if (n == 0 || 2 * tot < T) { puts("-1"); return 0; }  // 全部整只买也不够 m

    suf.assign(n + 1, 0);
    for (int i = n - 1; i >= 0; --i) suf[i] = suf[i + 1] + 2 * a[i];
    n1 = n / 2;
    leftMax = suf[0] - suf[n1];

    int maxL = n1, maxR = n - n1;
    L.assign(maxL + 1, {});
    R.assign(maxR + 1, {});
    leftDone.assign(maxL + 1, 0);
    rightDone.assign(maxR + 1, 0);

    for (int k = 0; k <= maxL + maxR; ++k) {
        for (int c = 0; c <= k && c <= maxL; ++c)
            if (!leftDone[c]) {
                genLeft(0, c, 0, L[c]);
                sort(L[c].begin(), L[c].end());
                leftDone[c] = 1;
            }
        for (int c = 0; c <= k && c <= maxR; ++c)
            if (!rightDone[c]) {
                genRight(n1, c, 0, R[c]);
                sort(R[c].begin(), R[c].end());
                rightDone[c] = 1;
            }
        for (int cL = max(0, k - maxR); cL <= k && cL <= maxL; ++cL) {
            int cR = k - cL;
            if (cR > maxR) continue;
            if (twoSum(L[cL], R[cR])) { printf("%d\n", k); return 0; }
        }
    }
    puts("-1");
    return 0;
}
