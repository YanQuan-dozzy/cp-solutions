// 蓝桥杯 2023 省赛 C/C++ C 组 · H · 异或和之差
//
// 题意：选两个不相交子段，使「两段异或和的差值」绝对值最大（取最优顺序）。
// 做法：设前缀异或 P[0..n]，子段 [l,r] 的异或 = P[r] ^ P[l-1]。
//       枚举分界 s（左段整体在 [1,s]，右段在 [s+1,n]），则
//       左段异或可取遍 {P[i]^P[j] | 0<=i<j<=s}，右段可取遍 {P[i]^P[j] | s<=i<j<=n}。
//       想最大化 |x-y|，只需知道两侧各自的最大、最小异或值，用 01 字典树边插入边查询即可。
// 复杂度：O(n log A)
#include <bits/stdc++.h>
using namespace std;

const int BITS = 21;        // A_i <= 2^20，前缀异或 < 2^21
const int INF = 1 << 30;

struct Trie {
    vector<array<int, 2>> ch;
    Trie(int cap) { ch.assign((size_t)cap * (BITS + 1) + 2, {-1, -1}); }
    int sz = 1;
    void clear() { sz = 1; ch[0] = {-1, -1}; }
    void insert(int x) {
        int node = 0;
        for (int b = BITS - 1; b >= 0; --b) {
            int bit = (x >> b) & 1;
            if (ch[node][bit] < 0) {
                ch[sz] = {-1, -1};
                ch[node][bit] = sz++;
            }
            node = ch[node][bit];
        }
    }
    int qmax(int x) const {
        int node = 0, res = 0;
        for (int b = BITS - 1; b >= 0; --b) {
            int bit = (x >> b) & 1, want = 1 - bit;
            if (ch[node][want] >= 0) { res |= 1 << b; node = ch[node][want]; }
            else node = ch[node][1 - want];
        }
        return res;
    }
    int qmin(int x) const {
        int node = 0, res = 0;
        for (int b = BITS - 1; b >= 0; --b) {
            int bit = (x >> b) & 1;
            if (ch[node][bit] >= 0) node = ch[node][bit];
            else { res |= 1 << b; node = ch[node][1 - bit]; }
        }
        return res;
    }
};

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> P(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        int x;
        scanf("%d", &x);
        P[i] = P[i - 1] ^ x;
    }

    Trie trie(n + 2);
    vector<int> lmin(n + 1, INF), lmax(n + 1, -1);
    int curMin = INF, curMax = -1;
    trie.insert(P[0]);
    for (int s = 1; s < n; ++s) {
        curMin = min(curMin, trie.qmin(P[s]));
        curMax = max(curMax, trie.qmax(P[s]));
        trie.insert(P[s]);
        lmin[s] = curMin; lmax[s] = curMax;
    }

    vector<int> rmin(n + 2, INF), rmax(n + 2, -1);
    trie.clear();
    curMin = INF; curMax = -1;
    trie.insert(P[n]);
    for (int s = n - 1; s >= 1; --s) {
        curMin = min(curMin, trie.qmin(P[s]));
        curMax = max(curMax, trie.qmax(P[s]));
        trie.insert(P[s]);
        rmin[s] = curMin; rmax[s] = curMax;
    }

    long long ans = 0;
    for (int s = 1; s < n; ++s) {
        if (lmax[s] < 0 || rmax[s] < 0) continue;
        ans = max({ans, (long long)lmax[s] - rmin[s], (long long)rmax[s] - lmin[s]});
    }
    printf("%lld\n", ans);
    return 0;
}
