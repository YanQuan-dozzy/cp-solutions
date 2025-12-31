// 蓝桥杯 2023 省赛 C/C++ C 组 · I · 公因数匹配
//
// 题意：找 i<j 使 gcd(A_i, A_j) > 1；多组时取 i 最小，再取 j 最小。
// 做法：从左往右扫，对每个数用最小质因子筛 log 时间分解出互不相同的质因子，
//       记录每个质因子「第一次出现的下标」；当前数的候选 i 就是它各质因子里最早出现的下标，
//       取最小的那个即为以该数为 j 时的最优 i。由于 j 递增，第一次让 i 严格变小时得到的就是答案。
// 复杂度：O(maxA log log + n log A)
#include <bits/stdc++.h>
using namespace std;

const int MAXA = 1000000;

int main() {
    static int spf[MAXA + 1];
    for (int i = 2; i <= MAXA; ++i) {
        if (!spf[i]) {
            for (long long j = i; j <= MAXA; j += i)
                if (!spf[j]) spf[j] = i;
        }
    }
    static int first[MAXA + 1];             // 0 表示还没出现

    int n;
    if (scanf("%d", &n) != 1) return 0;
    int bestI = INT_MAX, bestJ = INT_MAX;
    for (int idx = 1; idx <= n; ++idx) {
        int x;
        scanf("%d", &x);
        int cand = INT_MAX;
        int t = x;
        while (t > 1) {
            int p = spf[t];
            while (t % p == 0) t /= p;
            if (first[p] && first[p] < cand) cand = first[p];
        }
        if (cand < bestI) { bestI = cand; bestJ = idx; }
        t = x;
        while (t > 1) {
            int p = spf[t];
            while (t % p == 0) t /= p;
            if (!first[p]) first[p] = idx;
        }
    }
    if (bestI == INT_MAX) printf("-1 -1\n");
    else printf("%d %d\n", bestI, bestJ);
    return 0;
}
