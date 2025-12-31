// 蓝桥杯 2026 国赛 C/C++ A 组 · J · 不互质游戏
// 题意：每个数 x 可改为更小的 y，要求 gcd(x,y)>1；多堆独立，SG 值异或，非零先手小蓝胜。
// 做法：SG(x)=mex{ SG(y) : 1≤y<x, gcd(x,y)>1 }。
//   - 偶数 2k：可达所有更小偶数 2j（j<k），其 SG 为 j-1，覆盖 0..k-2，故 SG(2k)=k-1。
//   - 奇数 x：可达奇数 y 必与 x 共享某个质因子；按质因子维护已出现过的奇数 SG 位集；
//     可达偶数 2j 的 SG 为 j-1，对应候选值 v 时 j=v+1，合法当且仅当 2j<x 且 j 与 x 共享因子。
// 候选先查奇数位集，命中则跳过因子取模；未命中再做偶数可达判断。预处理到输入最大值，最后对各堆 SG 取异或。
// 复杂度：O(M·ω(M)·W + 总 mex 扫描)，M=max a_i ≤300000，W 为位集字数；实测 DP 约 1.6s（-O2）。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    vector<vector<int>> queries(T);
    int maxA = 1;
    for (int t = 0; t < T; ++t) {
        int n;
        cin >> n;
        queries[t].resize(n);
        for (int i = 0; i < n; ++i) {
            cin >> queries[t][i];
            maxA = max(maxA, queries[t][i]);
        }
    }

    vector<int> spf(maxA + 1);
    for (int i = 0; i <= maxA; ++i) spf[i] = i;
    for (int i = 2; i * i <= maxA; ++i) {
        if (spf[i] == i) {
            for (int j = i * i; j <= maxA; j += i)
                if (spf[j] == j) spf[j] = i;
        }
    }

    const int W = 40; // 2560 位，覆盖实测奇数 SG 上界 2053
    vector<int> g(maxA + 1, 0);
    vector<array<uint64_t, W>> pm(maxA + 1); // 按质因子记录已出现的奇数 SG 位集
    vector<int> fac;

    for (int x = 2; x <= maxA; ++x) {
        if (x % 2 == 0) { g[x] = x / 2 - 1; continue; }

        fac.clear();
        int y = x;
        while (y > 1) {
            int p = spf[y];
            fac.push_back(p);
            while (y % p == 0) y /= p;
        }

        array<uint64_t, W> m{};
        for (int p : fac)
            for (int w = 0; w < W; ++w) m[w] |= pm[p][w];

        int mex = 0;
        while (true) {
            int w = mex >> 6, b = mex & 63;
            bool oddHit = w < W && ((m[w] >> b) & 1ULL);
            if (!oddHit) {
                int j = mex + 1; // 偶数堆 2j 的 SG = j-1 = mex
                bool evenHit = (2LL * j < x);
                if (evenHit) {
                    evenHit = false;
                    for (int p : fac) if (j % p == 0) { evenHit = true; break; }
                }
                if (!evenHit) break;
            }
            ++mex;
        }
        g[x] = mex;
        for (int p : fac) pm[p][mex >> 6] |= 1ULL << (mex & 63);
    }

    for (int t = 0; t < T; ++t) {
        int xr = 0;
        for (int v : queries[t]) xr ^= g[v];
        cout << (xr != 0 ? "Yes" : "No") << '\n';
    }
    return 0;
}
