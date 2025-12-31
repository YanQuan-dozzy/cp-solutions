// L3-3 可怜的复杂度  ——  官方题解做法（hyluz.cn/post/20118.html）
//
// 答案 = Σ_z  Σ_{∅≠B⊆occ(z)} (-1)^{|B|-1} c(B)
//   z 为 x 的本质不同子串，occ(z) 为其出现左端点（升序），
//   c(B) = m^{n - |cov(B)|} · m^{eq(B)}
//   cov(B) = B 中各次出现覆盖的位置集合；eq(B) = 这些位置在
//   "相邻两次出现相交 ⇒ y[b_i:b_i+L-1] 的长 (b_i+L-b_{i+1}) 后缀 = 前缀" 约束下的等价类数。
//
// 官解把 2^{|occ|} 的子集枚举改成按出现顺序的 DP：状态 = (最后选中的 occurrence, 等价类划分 S)，
// |B| 的奇偶直接揉进权值符号（trick 1）。本实现额外做：
//   * 划分 S 做 interning（规范形串 → id），天然只访问可达状态（trick 2）；
//   * 缓存 (S, shift) → S'，整个组内复用。
//
// 关键引理：按顺序选，最后选中 i 时，已覆盖区域在 occ[j] (j>i) 右侧的部分恰为
//   [occ[j], occ[i]+L-1]，所以转移 i→j 的新增覆盖数只依赖 (i,j)：Δcov = min(L, occ[j]-occ[i])。
//
// 复杂度：O(Σ_z |occ(z)|^2 · #states(L))，#states(L) 即官解的 f(L)，f(100)=35200。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 998244353;

static ll pwM[128];
static ll pw(ll b, ll e) { b %= MOD; ll r = 1; while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; } return r; }

// ---------- 等价类划分的状态库（每个子串组一个实例） ----------
// 划分的规范形：pat[i] = 位置 i 所在等价类中的最小下标（是一个 0..L-1 的字节）。
struct StatePool {
    int L;
    unordered_map<string, int> ids;
    vector<string> pats;
    vector<int> ncls;                         // 等价类数
    vector<unordered_map<int, int>> trans;   // shift d -> 新 id

    explicit StatePool(int L_) : L(L_) {}

    int intern(const string& s) {
        auto it = ids.find(s);
        if (it != ids.end()) return it->second;
        int id = (int)pats.size();
        int c = 0; for (int i = 0; i < L; i++) if (s[i] == (char)i) c++;
        pats.push_back(s); ids.emplace(s, id); ncls.push_back(c); trans.emplace_back();
        return id;
    }
    // 施加约束 "位置 i 与 i+d 同类" (0 ≤ i, i+d < L)。对 base 的规范形直接重标。
    int applyShift(int base, int d) {
        {
            auto it = trans[base].find(d);
            if (it != trans[base].end()) return it->second;
        }
        string s = pats[base];
        // 小 L 下直接用 O(L^2) 重标：对每个 i，找到 i+d 的代表，把所有等于它的改为 i 的代表（取较小者）。
        for (int i = 0; i + d < L; i++) {
            int a = s[i], b = s[i + d];
            if (a == b) continue;
            if (a > b) swap(a, b);
            for (int k = 0; k < L; k++) if (s[k] == b) s[k] = (char)a;
        }
        int id = intern(s);
        trans[base].emplace(d, id);   // 注意：intern 可能扩容 trans，必须重新索引，不能持有之前的引用
        return id;
    }
};

// ---------- 单个子串组 ----------
static ll solveGroup(int n, ll m, int L, const vector<int>& occ) {
    int t = (int)occ.size();
    StatePool pool(L);
    string full;
    for (int i = 0; i < L; i++) full.push_back((char)i);
    int fullId = pool.intern(full);

    ll invM = pw(m, MOD - 2);
    vector<ll> invPw(n + 2);
    invPw[0] = 1;
    for (int i = 1; i <= n + 1; i++) invPw[i] = invPw[i - 1] * invM % MOD;

    // dp[j][S]：以 occ[j] 为最后选中的出现、划分 为 S 时，所有对应 B 的 (-1)^{|B|-1} m^{n-|cov|+eq} 之和
    vector<unordered_map<int, ll>> dp(t);
    ll ans = 0;
    for (int j = 0; j < t; j++) {
        // occ[j] 作为 B 的第一个元素：cov=L, eq=L, 符号 +  ⇒  m^n
        dp[j][fullId] = (dp[j][fullId] + pwM[n]) % MOD;
        // 以 j 结尾的所有 B 已齐（后续转移只会写入 k>j），累加
        for (auto& [sid, val] : dp[j]) ans = (ans + val) % MOD;
        // 转移到 k>j
        for (int k = j + 1; k < t; k++) {
            int d = occ[k] - occ[j];
            int dcov = min(L, d);                   // 新增覆盖数
            if (d >= L) {
                // 不相交：无新约束，S 不变；符号翻转，m^{-L}
                ll g = (MOD - invPw[L]) % MOD;
                for (auto& [sid, val] : dp[j]) dp[k][sid] = (dp[k][sid] + val * g) % MOD;
            } else {
                // 相交：长 (L-d) 的后缀 = 前缀 ⇒ 位置 i 与 i+d 同类 (0 ≤ i < L-d)
                for (auto& [sid, val] : dp[j]) {
                    int ns = pool.applyShift(sid, d);
                    int merged = pool.ncls[sid] - pool.ncls[ns];   // ≥0，合并掉的类数 ⇒ eq 减少 merged
                    ll g = (MOD - invPw[dcov] * invPw[merged] % MOD) % MOD;  // (-1)·m^{-Δcov}·m^{-merged}
                    dp[k][ns] = (dp[k][ns] + val * g) % MOD;
                }
            }
        }
    }
    return ans;
}

int main() {
    int T; scanf("%d", &T);
    while (T--) {
        int n; ll m; scanf("%d %lld", &n, &m);
        vector<ll> x(n);
        for (int i = 0; i < n; i++) scanf("%lld", &x[i]);
        pwM[0] = 1;
        for (int i = 1; i <= n; i++) pwM[i] = pwM[i - 1] * (m % MOD) % MOD;

        // ---- 子串分组：值域压缩后用 map<vector<int>, vector<int>> ----
        vector<ll> sx(x);
        sort(sx.begin(), sx.end()); sx.erase(unique(sx.begin(), sx.end()), sx.end());
        vector<int> r(n);
        for (int i = 0; i < n; i++) r[i] = (int)(lower_bound(sx.begin(), sx.end(), x[i]) - sx.begin());
        map<vector<int>, vector<int>> groups;
        for (int a = 0; a < n; a++) {
            vector<int> cur;
            for (int b = a; b < n; b++) {
                cur.push_back(r[b]);
                groups[cur].push_back(a);
            }
        }
        ll ans = 0;
        for (auto& [key, occ] : groups) ans = (ans + solveGroup(n, m, (int)key.size(), occ)) % MOD;
        printf("%lld\n", ans);
    }
    return 0;
}
