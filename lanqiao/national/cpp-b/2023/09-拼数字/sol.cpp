// 拼数字（17111）
// 用 n 个 '3' 和 m 个 '2' 拼出尽可能大的、能被 2023 整除的数，输出该数（无解输出 -1）。
// 思路：数位越靠前权重越大，所以先把所有位都放 3，再尽量把「低位」的 3 换成 2 来凑整除。
//   10^k mod 2023 只有 2023 种取值，用 bitset 做背包：reachable[j] 表示用 j 个 2 时
//   能凑出的余数集合；g[j][r] 记录凑出余数 r 最少需要几位。
//   因为 2 的数量可以很多，按 816 个一组批量替换，剩下的零头再查表。
// 复杂度：O(O * mod * mod / 64)，O = 1632 为周期长度
#include <bits/stdc++.h>
using namespace std;

static const int MOD = 2023;
static const int BLOCK = 816;            // 一个批量处理的块长
static const int PERIOD = BLOCK * 2;     // 预处理的长度
static const int MAXN = 2000005;
static const int INF = 0x3f3f3f3f;

int pow10mod[PERIOD + 5];
bitset<MOD> reachable[2][PERIOD + 5];    // 滚动数组：用 j 个 2 能凑出的余数
bitset<MOD> seen[PERIOD + 5];            // 上一次的状态，用来发现新余数
int minLen[PERIOD + 5][MOD + 5];         // 凑出余数 r 最少需要的位数

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // 预处理 10 的幂
    long long p = 1;
    for (int i = 1; i <= PERIOD; ++i) {
        pow10mod[i] = (int)p;
        p = p * 10 % MOD;
    }

    memset(minLen, 0x3f, sizeof(minLen));
    reachable[0][0][0] = 1;

    for (int len = 1, cur = 1; len <= PERIOD; ++len, cur ^= 1) {
        for (int used = 0; used < PERIOD; ++used) {
            reachable[cur][used] |= reachable[cur ^ 1][used];
            if (used == 0) continue;
            // 在末尾添一个 2：余数整体平移 pow10mod[len] 位（bitset 里手动环移）
            reachable[cur][used] |= (reachable[cur ^ 1][used - 1] << pow10mod[len]) |
                                    (reachable[cur ^ 1][used - 1] >> (MOD - pow10mod[len]));

            if ((seen[used] ^ reachable[cur][used]).any()) {
                for (int r = 0; r < MOD; ++r)
                    if (minLen[used][r] == INF && reachable[cur][used][r]) minLen[used][r] = len;
            }
            seen[used] = reachable[cur][used];
        }
    }

    int n, m;
    cin >> n >> m;
    swap(n, m);
    n += m;

    vector<int> ans(n + 1, 3);
    long long remainder = 0, base = 1;
    for (int i = 1; i <= n; ++i) {       // 全 3 时的余数
        remainder = (remainder + 3 * base) % MOD;
        base = base * 10 % MOD;
    }

    int filled = 0;                      // 已经换成 2 的前缀长度
    while (m >= PERIOD) {                // 整块替换：每块 816 位
        m -= BLOCK;
        for (int i = filled + 1; i <= filled + BLOCK; ++i) ans[i] = 2;
        filled += BLOCK;
    }
    while (m > 0) {                      // 零头：查表找最少位数
        int need = minLen[m][remainder];
        if (filled + need > n) { cout << -1 << '\n'; return 0; }
        ans[filled + need] = 2;
        remainder = (remainder - pow10mod[need] + MOD) % MOD;
        --m;
    }

    for (int i = n; i >= 1; --i) cout << ans[i];
    cout << '\n';
    return 0;
}
