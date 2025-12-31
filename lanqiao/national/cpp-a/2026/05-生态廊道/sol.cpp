// 蓝桥杯 2026 国赛 C/C++ A 组 · E · 生态廊道
// 题意：数组上选两个互不重叠、长度为 3 的连续区间（起点 |i-j|≥3），各自内部重排，最大化相邻异或之和。
// 做法：每个长度 3 块只有 6 种排列。先求单块在原邻居下的最大增益 best[i]。
// 两块相隔至少一个位置（j≥i+4）时边界边互不影响，增益直接相加，用前缀最大值 O(n) 配对。
// 两块相邻（j=i+3）时共享中间边界边，需 6×6 联合枚举。
// 复杂度：O(n·6²)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> a(n);
    for (auto &x : a) cin >> x;

    vector<long long> e(n - 1);
    long long S = 0;
    for (int i = 0; i + 1 < n; ++i) {
        e[i] = a[i] ^ a[i + 1];
        S += e[i];
    }

    vector<array<int, 3>> perms = {
        {0, 1, 2}, {0, 2, 1}, {1, 0, 2},
        {1, 2, 0}, {2, 0, 1}, {2, 1, 0}
    };

    // best[i]：单独重排起点 i 的块所能得到的最大增益。
    vector<long long> best(n - 2, 0);
    for (int i = 0; i <= n - 3; ++i) {
        array<long long, 3> v = {a[i], a[i + 1], a[i + 2]};
        long long old = e[i] + e[i + 1];
        if (i > 0) old += e[i - 1];
        if (i + 3 < n) old += e[i + 2];

        long long mx = LLONG_MIN;
        for (auto &p : perms) {
            long long nw = (v[p[0]] ^ v[p[1]]) + (v[p[1]] ^ v[p[2]]);
            if (i > 0) nw += a[i - 1] ^ v[p[0]];
            if (i + 3 < n) nw += v[p[2]] ^ a[i + 3];
            mx = max(mx, nw - old);
        }
        best[i] = mx;
    }

    long long maxGain = 0;

    // 不相邻：右块 j，左块 i ≤ j-4。
    vector<long long> pref(n - 2, LLONG_MIN);
    for (int j = 0; j <= n - 3; ++j) {
        pref[j] = best[j];
        if (j > 0) pref[j] = max(pref[j], pref[j - 1]);
    }
    for (int j = 4; j <= n - 3; ++j) {
        maxGain = max(maxGain, best[j] + pref[j - 4]);
    }

    // 相邻：右块起点 i+3，联合枚举两块排列。
    for (int i = 0; i + 5 < n; ++i) {
        array<long long, 3> A = {a[i], a[i + 1], a[i + 2]};
        array<long long, 3> B = {a[i + 3], a[i + 4], a[i + 5]};
        long long old = e[i] + e[i + 1] + e[i + 2] + e[i + 3] + e[i + 4];
        if (i > 0) old += e[i - 1];
        if (i + 6 < n) old += e[i + 5];

        for (auto &p : perms) {
            for (auto &q : perms) {
                long long nw = A[p[0]] ^ A[p[1]];
                nw += A[p[1]] ^ A[p[2]];
                nw += A[p[2]] ^ B[q[0]];
                nw += B[q[0]] ^ B[q[1]];
                nw += B[q[1]] ^ B[q[2]];
                if (i > 0) nw += a[i - 1] ^ A[p[0]];
                if (i + 6 < n) nw += B[q[2]] ^ a[i + 6];
                maxGain = max(maxGain, nw - old);
            }
        }
    }

    cout << S + maxGain << '\n';
    return 0;
}
