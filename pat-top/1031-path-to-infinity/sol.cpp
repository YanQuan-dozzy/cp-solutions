#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// 1031 Path to Infinity
//
// 运算符同级、严格从左到右折叠求值：v <- v op d。
// 正向「从起点往外推」的状态是 (剩余板子, 当前值)，长尾很离谱（全不同数字时会爆）。
// 这里反过来做：对每个 (已用板子) 状态，统计「哪些当前值 v 能走到目标」，即
//     f_state(v) = 完成剩余部分的方案数
// 反向递推只需保留真正能到达目标的值，规模小得多：
//     f_state(v) = Σ_{op,d} f_next(apply(v,op,d))
// 因为 apply 对 v 是双射，可以从 next 的「值集合」反推出 v：
//     '+' : v = w - d    '-' : v = w + d    '*' : v = w / d（要求整除）
//
// 麻烦只有一处：* 0 会让**任何** v 都变成 0，反推出的 v 有无穷多个。
// 于是每个状态拆成两部分：U（对所有 v 都成立的方案数）+ 有限表 F(v -> 方案数)。
//
// 板子按「标签」计数（相同数字的不同板子视为不同），最后除以 ∏(重复数字的阶乘)
// 就是题目要的「不同表达式」个数。
//
// 输出字典序最小表达式：从前往后逐字符尝试 ASCII 升序（'0'..'9'、'*' < '+' < '-'），
// 只要「选它之后还能走通」就定下这一位。

static const char OPCH[3] = {'*', '+', '-'};   // 同时是 ASCII 升序

int n;
ll target;
int digit[12];
int cPlus, cMinus, cMul;
int full;

int K;                                     // 每个 mask 对应的 (p,m,q) 组合数
static vector<ll> U;                       // 每个状态对「任意 v」都成立的方案数
static vector<char> done_;
static vector<unordered_map<ll, ll>> F;    // 每个状态的有限表

static inline int code(int mask, int p, int m, int q) {
    return mask * K + (p * (cMinus + 1) + m) * (cMul + 1) + q;
}

// 反推：状态 (mask,p,m,q) = 已用掉这些板子（p/m/q 分别是已用的 +、-、* 个数）
static void solve(int mask, int p, int m, int q) {
    int id = code(mask, p, m, q);
    if (done_[id]) return;
    done_[id] = 1;

    if (p == cPlus && m == cMinus && q == cMul) {       // 板子全部用完
        if (mask == full) F[id][target] = 1;            // 此时 v 必须正好是 target
        return;
    }

    for (int i = 0; i < n; ++i) {
        if (mask >> i & 1) continue;
        int nmask = mask | (1 << i);
        int d = digit[i];
        for (int o = 0; o < 3; ++o) {
            int np = p, nm = m, nq = q;
            if (o == 0) { if (q >= cMul)  continue; nq = q + 1; }
            else if (o == 1) { if (p >= cPlus) continue; np = p + 1; }
            else { if (m >= cMinus) continue; nm = m + 1; }

            solve(nmask, np, nm, nq);
            int cid = code(nmask, np, nm, nq);

            U[id] += U[cid];                    // 子状态的「任意 v 都行」部分整体上移
            for (const auto& kv : F[cid]) {
                ll w = kv.first, c = kv.second;
                ll v;
                if (o == 0) {                   // v * d = w
                    if (d == 0) {
                        if (w != 0) continue;
                        U[id] += c;             // 乘 0：任何 v 都能到 w = 0
                        continue;
                    }
                    if (w % d != 0) continue;
                    v = w / d;
                } else if (o == 1) {            // v + d = w
                    v = w - d;
                } else {                        // v - d = w
                    v = w + d;
                }
                F[id][v] += c;
            }
        }
    }
}

// 状态 (mask,p,m,q) 下，当前值为 v 时能走到目标的方案数
static ll countAt(int mask, int p, int m, int q, ll v) {
    solve(mask, p, m, q);
    int id = code(mask, p, m, q);
    ll r = U[id];
    auto it = F[id].find(v);
    if (it != F[id].end()) r += it->second;
    return r;
}

// 找第一个「值等于 val 且还没用」的板子，返回下标；没有返回 -1
static int pickItem(int mask, int val) {
    for (int i = 0; i < n; ++i)
        if (digit[i] == val && !(mask >> i & 1)) return i;
    return -1;
}

int main() {
    ll m;
    if (scanf("%d %lld", &n, &m) != 2) return 0;
    char sbuf[64], tbuf[64];
    if (scanf("%s %s", sbuf, tbuf) != 2) return 0;
    for (int i = 0; i < n; ++i) digit[i] = sbuf[i] - '0';
    for (int i = 0; i < n - 1; ++i) {
        if (tbuf[i] == '*') ++cMul;
        else if (tbuf[i] == '+') ++cPlus;
        else ++cMinus;
    }
    target = m;
    full = (1 << n) - 1;
    K = (cPlus + 1) * (cMinus + 1) * (cMul + 1);

    int states = (1 << n) * K;
    U.assign(states, 0);
    done_.assign(states, 0);
    F.assign(states, {});

    // 第一个数字没有前置运算符，单独处理
    ll labeled = 0;
    for (int i = 0; i < n; ++i)
        labeled += countAt(1 << i, 0, 0, 0, (ll)digit[i]);

    // 标签计数 -> 多重集计数
    int cnt[10] = {0};
    for (int i = 0; i < n; ++i) ++cnt[digit[i]];
    ll div = 1;
    for (int d = 0; d < 10; ++d)
        for (int k = 2; k <= cnt[d]; ++k) div *= k;

    ll total = labeled / div;
    if (total == 0) {
        printf("0\nImpossible\n");
        return 0;
    }

    // 逐位贪心：ASCII 升序里第一个「还能走通」的字符
    string expr;
    expr.reserve(2 * n - 1);
    int mask = 0, p = 0, m2 = 0, q = 0;
    ll v = 0;

    for (int val = 0; val <= 9; ++val) {
        int it = pickItem(mask, val);
        if (it < 0) continue;
        if (countAt(1 << it, 0, 0, 0, (ll)val) > 0) {
            mask |= 1 << it;
            v = val;
            expr.push_back(char('0' + val));
            break;
        }
    }

    while ((int)expr.size() < 2 * n - 1) {
        int op = -1;
        for (int o = 0; o < 3 && op < 0; ++o) {          // '*' < '+' < '-'
            if (o == 0 && q >= cMul) continue;
            if (o == 1 && p >= cPlus) continue;
            if (o == 2 && m2 >= cMinus) continue;
            for (int val = 0; val <= 9; ++val) {
                int it = pickItem(mask, val);
                if (it < 0) continue;
                ll nv = (o == 0) ? v * val : (o == 1 ? v + val : v - val);
                if (countAt(mask | (1 << it), p + (o == 1), m2 + (o == 2), q + (o == 0), nv) > 0) {
                    op = o;
                    break;
                }
            }
        }
        // 定下运算符
        expr.push_back(OPCH[op]);
        if (op == 0) ++q; else if (op == 1) ++p; else ++m2;

        for (int val = 0; val <= 9; ++val) {             // 再定数字
            int it = pickItem(mask, val);
            if (it < 0) continue;
            ll nv = (op == 0) ? v * val : (op == 1 ? v + val : v - val);
            if (countAt(mask | (1 << it), p, m2, q, nv) > 0) {
                mask |= 1 << it;
                v = nv;
                expr.push_back(char('0' + val));
                break;
            }
        }
    }

    printf("%lld\n%s\n", total, expr.c_str());
    return 0;
}
