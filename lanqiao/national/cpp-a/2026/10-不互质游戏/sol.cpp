// 蓝桥杯 2026 国赛 C/C++ A 组 · J · 不互质游戏
// 题意：每个数 x 可改为更小的 y，要求 gcd(x,y)>1；多堆独立，SG 值异或，非零先手小蓝胜。
// 做法：SG(x)=mex{ SG(y) : 1≤y<x, gcd(x,y)>1 }。
//   - 偶数 2k：可达所有更小偶数 2j（j<k），其 SG 为 j-1，覆盖 0..k-2，故 SG(2k)=k-1。
//   - 奇数 x：可达后继都与 x 共享某个质因子 p；按质因子维护「已出现 SG 值」的记录，
//     计算 SG(x) 时把 x 各质因子的记录 OR 进并集缓冲，第一个未出现的位即为 mex；
//     算完后把 SG(x) 插入 x 各质因子的记录。
// 内存优化（混合结构）：
//   - 小质数 p ≤ 548（>sqrt(300000)）：每张固定稠密位集，位宽固定覆盖偶数 SG 上界。
//   - 大质数 p > 548：x ≤ 300000 至多含一个大质因子，每个大质数只存其倍数已出现
//     SG 值的 int 列表；大质数用索引映射，避免为 30 万个数各建空 vector。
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

    // 最小质因子筛
    vector<int> spf(maxA + 1);
    for (int i = 0; i <= maxA; ++i) spf[i] = i;
    for (int i = 2; i * i <= maxA; ++i) {
        if (spf[i] == i) {
            for (int j = i * i; j <= maxA; j += i)
                if (spf[j] == j) spf[j] = i;
        }
    }

    // 位宽固定为 150000：偶数 SG(2k)=k-1，M=300000 时上界为 149999。
    const int BITS = 150000;
    const int W = (BITS + 63) / 64;   // 2344 个 64 位字
    const int SMALL_T = 548;          // > sqrt(300000)
    vector<int> smallId(maxA + 1, -1), largeId(maxA + 1, -1);
    vector<vector<uint64_t>> small;    // 小质数位集
    vector<vector<int>> large;        // 大质数 SG 列表
    for (int p = 2; p <= maxA; ++p) {
        if (spf[p] == p) {
            if (p <= SMALL_T) {
                smallId[p] = small.size();
                small.push_back(vector<uint64_t>(W, 0));
            } else {
                largeId[p] = large.size();
                large.push_back({});
            }
        }
    }

    vector<int> sg(maxA + 1, 0);
    vector<uint64_t> tmp(W, 0);       // 复用的并集位集缓冲区

    for (int x = 2; x <= maxA; ++x) {
        if (x % 2 == 0) {
            sg[x] = x / 2 - 1;
        } else {
            int fc = 0, f[8];
            int y = x;
            while (y > 1) {
                int p = spf[y];
                f[fc++] = p;
                while (y % p == 0) y /= p;
            }
            bool isPrime = (fc == 1 && f[0] == x);
            if (!isPrime) {
                fill(tmp.begin(), tmp.end(), 0);
                for (int i = 0; i < fc; ++i) {
                    int p = f[i];
                    if (p <= SMALL_T) {
                        const auto &b = small[smallId[p]];
                        for (int w = 0; w < W; ++w) tmp[w] |= b[w];
                    } else {
                        for (int v : large[largeId[p]])
                            tmp[v >> 6] |= 1ULL << (v & 63);
                    }
                }
                // ~word + ctz 找并集第一个 0 位，即 mex
                int mex = 0;
                while (true) {
                    int w = mex >> 6, b = mex & 63;
                    uint64_t u = tmp[w];
                    uint64_t avail = ~u & (~((1ULL << b) - 1));
                    if (avail) { mex = 64 * w + __builtin_ctzll(avail); break; }
                    mex = (w + 1) * 64;
                }
                sg[x] = mex;
            }
        }

        // 把本数 SG 记入各质因子记录
        int y = x;
        while (y > 1) {
            int p = spf[y];
            if (p <= SMALL_T) {
                int ww = sg[x] >> 6;
                if (ww < W) small[smallId[p]][ww] |= 1ULL << (sg[x] & 63);
            } else {
                large[largeId[p]].push_back(sg[x]);
            }
            while (y % p == 0) y /= p;
        }
    }

    for (int t = 0; t < T; ++t) {
        int xr = 0;
        for (int v : queries[t]) xr ^= sg[v];
        cout << (xr != 0 ? "Yes" : "No") << '\n';
    }
    return 0;
}
