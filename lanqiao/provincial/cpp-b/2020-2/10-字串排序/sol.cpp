// 蓝桥杯 2020 省赛 B 组（第二场）J · 字串排序
//
// 题意：给定 V，找一个只含小写字母的串，使它的「冒泡排序交换次数」恰好为 V。
//   交换次数 = 逆序对数。要求：长度最短；长度相同则字典序最小。
//
// 第一步：最短长度 L。
//   L 个字符分给 26 个字母，出现次数 cnt[i]，逆序对最大出现在「小字母全排在大字母之后」
//   （即递减排列），此时逆序对 = 不同字母对 = (L^2 - sum cnt_i^2) / 2。
//   要让这个值最大，cnt 必须尽量平均：26 个字母各 L/26 个，余数分配给其中若干个。
//   从 L = 1 开始递增，第一个满足 maxInv(L) >= V 的就是答案长度（V <= 1e5 时 L <= 457）。
//
// 第二步：字典序最小。
//   从左到右逐位贪心。对第 pos 位，字符 c 从 'a' 往上试：
//     g      = 前缀中严格大于 c 的字符数（放下 c 时新增的逆序对数）
//     need   = V - 已累计逆序 - g（剩下的 rem 个位置要凑出的逆序对）
//     若 0 <= need <= maxAdd(前缀, rem)，说明放 c 之后仍然可行，c 就是本位的最小可行字符。
//
//   maxAdd(前缀, rem)：给定已放前缀，剩余 rem 个位置最多能贡献多少逆序对。
//     设 G[x] = 前缀中严格大于 x 的字符数。若剩余字符出现 cnt[x] 次，贡献为
//         sum_x cnt[x] * G[x]  +  (rem^2 - sum_x cnt[x]^2) / 2
//     前半是「与已放前缀构成的逆序对」，后半是「剩余字符内部递减排列构成的逆序对」。
//     这关于 cnt 是凹函数，最优解满足 cnt[x] 尽量接近 G[x] + mu，用「水位法」求解：
//     先按 sum cnt = rem 解出 mu，把 cnt 为负的字母剔除重算，最后 round 并微调。
//
// 复杂度：L * 26 次可行性判断，每次 O(26 * 26)，总量约 1e7，实测 < 0.1 s。
#include <bits/stdc++.h>
#include <cassert>
using namespace std;

// 长度 L、字母表 26 时能达到的最大逆序对数
static long long maxInvLen(int L) {
    int q = L / 26, r = L % 26;                 // r 个字母出现 q+1 次，其余 q 次
    long long same = 0;
    same += 1LL * (26 - r) * q * (q - 1) / 2;   // C(q, 2)
    same += 1LL * r * q * (q + 1) / 2;          // C(q+1, 2)
    return 1LL * L * (L - 1) / 2 - same;
}

// 前缀固定后，剩余 rem 个位置能贡献的最大逆序对数
static long long maxAdd(const array<int, 26> &pre, int rem) {
    if (rem <= 0) return 0;

    int G[26];
    int acc = 0;
    for (int x = 25; x >= 0; --x) {             // G[x] = sum_{y > x} pre[y]
        G[x] = acc;
        acc += pre[x];
    }

    // 水位法：cnt[x] = max(0, G[x] + mu)，被置 0 的字母退出后重算 mu
    vector<char> alive(26, 1);
    while (true) {
        long long sumG = 0;
        int k = 0;
        for (int x = 0; x < 26; ++x)
            if (alive[x]) { sumG += G[x]; ++k; }
        if (k == 0) break;
        double mu = (double)((long long)rem - sumG) / k;
        bool changed = false;
        for (int x = 0; x < 26; ++x)
            if (alive[x] && G[x] + mu < 0) { alive[x] = 0; changed = true; }
        if (!changed) break;
    }

    long long sumG = 0;
    int k = 0;
    for (int x = 0; x < 26; ++x)
        if (alive[x]) { sumG += G[x]; ++k; }
    double mu = k ? (double)((long long)rem - sumG) / k : 0.0;

    vector<int> cnt(26, 0);
    int total = 0;
    for (int x = 0; x < 26; ++x) {
        if (!alive[x]) continue;
        int c = (int)llround(G[x] + mu);
        if (c < 0) c = 0;
        cnt[x] = c;
        total += c;
    }
    // round 之后与 rem 差几个单位，按边际收益补齐 / 削减
    while (total < rem) {
        int best = -1;
        double bv = -1e18;
        for (int x = 0; x < 26; ++x)
            if (alive[x]) {
                double val = G[x] - cnt[x];           // 增加一个 x 的边际收益
                if (val > bv) { bv = val; best = x; }
            }
        if (best < 0) break;
        ++cnt[best];
        ++total;
    }
    while (total > rem) {
        int best = -1;
        double bv = 1e18;
        for (int x = 0; x < 26; ++x)
            if (alive[x] && cnt[x] > 0) {
                double val = G[x] - cnt[x] + 1;       // 减少一个 x 的边际损失
                if (val < bv) { bv = val; best = x; }
            }
        if (best < 0) break;
        --cnt[best];
        --total;
    }

    long long lin = 0, sq = 0;
    for (int x = 0; x < 26; ++x) {
        lin += 1LL * cnt[x] * G[x];
        sq += 1LL * cnt[x] * cnt[x];
    }
    return lin + (1LL * rem * rem - sq) / 2;
}

int main() {
    int V;
    if (scanf("%d", &V) != 1) return 0;

    int L = 1;
    while (maxInvLen(L) < V) ++L;

    array<int, 26> pre{};
    long long inv = 0;
    string ans;

    for (int pos = 0; pos < L; ++pos) {
        int rem = L - pos - 1;
        bool placed = false;
        for (int c = 0; c < 26; ++c) {
            ++pre[c];
            long long g = 0;
            for (int y = c + 1; y < 26; ++y) g += pre[y];   // 新增逆序对
            long long need = V - inv - g;
            if (need >= 0 && need <= maxAdd(pre, rem)) {
                ans.push_back(char('a' + c));
                inv += g;
                placed = true;
                break;
            }
            --pre[c];
        }
        if (!placed) break;                                  // 理论上不会发生
    }

    // 自检：长度正确且逆序对被精确凑出（比赛提交时可去掉）
    long long check = 0;
    for (int i = 0; i < (int)ans.size(); ++i)
        for (int j = i + 1; j < (int)ans.size(); ++j)
            if (ans[i] > ans[j]) ++check;
    assert((int)ans.size() == L && check == V);

    printf("%s\n", ans.c_str());
    return 0;
}
