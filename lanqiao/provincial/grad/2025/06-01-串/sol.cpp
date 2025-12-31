// 蓝桥杯 2025 省赛 研究生组 · F · 01 串
//
// 题意：由 0,1,2,3... 的二进制表示拼成的无限串（0 1 10 11 100 ...），求前 x 位里有多少个 1。
// 做法：按「二进制长度」分块统计。
//   j 位数（2^{j-1}..2^j-1）共 2^{j-1} 个，总长 j*2^{j-1}，其中 1 的总数
//   = 2^{j-1}（最高位）+ (j-1)*2^{j-2}（其余位各占一半）。
//   先吃掉完整块，再在块内用 countOnes(0..m) 闭式求整段，最后处理不足一个数的 r 个前缀位。
// 复杂度：O(log x)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef __int128 lll;

// 0..m 的二进制表示中 1 的总数（不含前导零）
static ll countOnes(ll m) {
    if (m < 0) return 0;
    ll res = 0;
    for (int b = 0; b < 63; ++b) {
        ll half = 1LL << b, period = half << 1;
        ll full = (m + 1) / period * half;
        ll rest = (m + 1) % period - half;
        res += full + (rest > 0 ? rest : 0);
    }
    return res;
}

int main() {
    ll x;
    if (scanf("%lld", &x) != 1) return 0;
    lll used = 1;          // 数字 0 的 "0" 占 1 位，贡献 0 个 1
    lll ones = 0;
    int j = 1;
    while (true) {
        lll blkLen = (lll)j << (j - 1);
        lll blkOnes = (j == 1) ? 1 : ((lll)1 << (j - 1)) + (lll)(j - 1) * ((lll)1 << (j - 2));
        if (used + blkLen <= x) {
            used += blkLen;
            ones += blkOnes;
            ++j;
        } else {
            break;
        }
    }
    ll rem = (ll)(x - used);                      // 当前块内还要取的位数
    int len = j;                                  // 当前块每个数长 len 位
    ll v0 = 1LL << (len - 1);                     // 块内第一个数
    ll cnt = rem / len, r = rem % len;
    if (cnt > 0) ones += countOnes(v0 + cnt - 1) - countOnes(v0 - 1);
    if (r > 0) {
        ll v = v0 + cnt;
        ones += 1;                                 // 最高位一定是 1
        if (r > 1) {
            ll low = (v - v0) >> (len - r);         // 取低 len-1 位中的最高 r-1 位
            ones += __builtin_popcountll((unsigned long long)low);
        }
    }
    // 输出 __int128
    if (ones == 0) { puts("0"); return 0; }
    string out;
    lll t = ones;
    while (t) { out.push_back(char('0' + (int)(t % 10))); t /= 10; }
    reverse(out.begin(), out.end());
    puts(out.c_str());
    return 0;
}
