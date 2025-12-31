// 蓝桥杯 2024 国赛 研究生组 · J · 药剂
// 题意：N 瓶试剂，每步等概率选两瓶合并，新值各 1/2 取 x+y 或 x*y；
// 题目归一化因子恰好抵消概率，输出 = 所有合并历史（选瓶序列 × 每步 +/× 选择）
// 末值之和，全程对 mo 取模（mo 不一定是质数，不能用逆元）。
//
// 关键结论：任意历史下末值关于初始魔法值集合 S 必为初等对称多项式
//   F_n(S) = Σ_{r=1..n} c_{n,r} · e_r(S)，
// 其中 e_r = Σ_{i1<...<ir} a_{i1}...a_{ir}。
// 系数递推（对「先合并一对 (i,j)」一层展开，用对称多项式恒等式整理）：
//   c_{n,r} = (n-1)(n-r) c_{n-1,r} + C(r,2) c_{n-1,r-1}，c_{1,1}=1。
// 复杂度 O(N²) 时间、O(N) 空间，可过 N≤3000。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long mo;
    cin >> n >> mo;
    vector<long long> a(n);
    for (auto &x : a) { cin >> x; x %= mo; }

    if (n == 1) {
        cout << a[0] % mo << "\n";
        return 0;
    }

    // e[r]：当前已读入数的 r 次初等对称多项式（模 mo）
    vector<long long> e(n + 1, 0);
    e[0] = 1;
    int deg = 0;
    for (long long x : a) {
        ++deg;
        for (int r = deg; r >= 1; --r)
            e[r] = (e[r] + x * e[r - 1]) % mo;
    }

    // prev[r] = c_{k-1,r}，从 k=1 递推到 k=n
    vector<long long> prev(n + 1, 0), cur(n + 1, 0);
    prev[1] = 1 % mo;
    for (int k = 2; k <= n; ++k) {
        fill(cur.begin(), cur.end(), 0);
        for (int r = 1; r <= k; ++r) {
            long long keep = (long long)(k - 1) * (k - r) % mo * prev[r] % mo;
            long long pair = (long long)r * (r - 1) / 2 % mo * prev[r - 1] % mo;
            cur[r] = (keep + pair) % mo;
        }
        prev.swap(cur);
    }

    long long ans = 0;
    for (int r = 1; r <= n; ++r)
        ans = (ans + prev[r] * e[r]) % mo;
    cout << ans << "\n";
    return 0;
}
