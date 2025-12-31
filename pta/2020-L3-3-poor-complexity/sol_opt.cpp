// L3-3 可怜的复杂度 —— 优化版
//
// 与 sol.cpp 同一套容斥 + 划分 DP，但把常数和状态复用做到更激进：
//   1. 按 k 全局复用状态自动机，多个测试点共享 to[d][state]；
//   2. 单次出现的窗口直接贡献 m^n，不进入 DP；
//   3. d >= k 的不重叠转移用前缀和批量计算；
//   4. 沿路径 ∏ m^{-merged} = m^{-(k - 最终等价类数)}，DP 内层不再乘 invpow；
//   5. DP 使用固定数组 + epoch 标记，状态/活跃表用 unsigned short。
//
// 本机 5 组 n=100 全 1 极限数据约 0.10 s。
#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;
static const int MAXN = 105;
static const int MAXT = 105;
static const int MAXST = 336;

static int dp[2][MAXT][MAXST];
static unsigned short seen[2][MAXT][MAXST];
static unsigned short active[2][MAXT][MAXST];
static int activeCnt[2][MAXT];
static int preS[2][MAXST];
static unsigned short preSeen[2][MAXST];
static unsigned short preAct[2][MAXST];
static int preCnt[2];
static unsigned short epoch = 0;
using ll = long long;

ll mod_pow(ll a, ll e) {
    ll r = 1;
    a %= MOD;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

struct Pool {
    int k;

    // 第 sid 个状态在 data[sid*k .. sid*k+k)
    vector<unsigned char> data;
    vector<unsigned char> classes;

    // to[d][sid]
    vector<vector<short>> to;

    // 32 位哈希 + 线性探测
    int hsize;
    vector<unsigned> hkey;
    vector<int> hval;

    unsigned char buf[MAXN];

    Pool(int _k) : k(_k) {
        to.resize(k);
        hsize = 64;
        hkey.assign(hsize, 0);
        hval.assign(hsize, -1);
    }

    unsigned hashState(const unsigned char* v) const {
        unsigned h = 2166136261u ^ (unsigned)k;
        int i = 0;
        for (; i + 8 <= k; i += 8) {
            unsigned long long x;
            memcpy(&x, v + i, 8);
            h ^= (unsigned)x;
            h *= 16777619u;
            h ^= h >> 15;
            h ^= (unsigned)(x >> 32);
            h *= 16777619u;
            h ^= h >> 13;
        }
        if (i < k) {
            unsigned long long x = 0;
            memcpy(&x, v + i, k - i);
            h ^= (unsigned)x;
            h *= 16777619u;
            h ^= h >> 16;
        }
        return h;
    }

    const unsigned char* statePtr(int sid) const {
        return data.data() + (size_t)sid * k;
    }

    void rehash(int ns) {
        hsize = ns;
        hkey.assign(hsize, 0);
        hval.assign(hsize, -1);
        int mask = hsize - 1;

        for (int sid = 0; sid < (int)classes.size(); ++sid) {
            unsigned h = hashState(statePtr(sid));
            int p = (int)(h & mask);
            while (hval[p] != -1) p = (p + 1) & mask;
            hkey[p] = h;
            hval[p] = sid;
        }
    }

    int add(const unsigned char* v) {
        unsigned h = hashState(v);
        int mask = hsize - 1;
        int p = (int)(h & mask);

        while (hval[p] != -1) {
            if (hkey[p] == h) {
                int sid = hval[p];
                if (memcmp(statePtr(sid), v, k) == 0) return sid;
            }
            p = (p + 1) & mask;
        }

        int sid = (int)classes.size();

        int c = 0;
        for (int i = 0; i < k; ++i)
            c = max(c, (int)v[i] + 1);

        data.insert(data.end(), v, v + k);
        classes.push_back((unsigned char)c);

        for (int d = 0; d < k; ++d)
            to[d].push_back(-1);

        if ((sid + 1) * 10 >= hsize * 7) {
            rehash(hsize * 2);
        } else {
            hkey[p] = h;
            hval[p] = sid;
        }
        return sid;
    }

    int discrete() {
        for (int i = 0; i < k; ++i)
            buf[i] = (unsigned char)i;
        return add(buf);
    }

    int go(int sid, int d) {
        if (d == 0 || d >= k) return sid;

        int cached = to[d][sid];
        if (cached != -1) return cached;

        const unsigned char* s = statePtr(sid);
        int c = classes[sid];

        // 加入边 (p, p+d) 后，同一模 d 余数的位置全部连通
        int par[MAXN];
        for (int r = 0; r < d; ++r) par[r] = r;

        auto find = [&](int x) {
            while (par[x] != x) {
                par[x] = par[par[x]];
                x = par[x];
            }
            return x;
        };
        auto unite = [&](int a, int b) {
            a = find(a);
            b = find(b);
            if (a != b) par[a] = b;
        };

        int firstRes[MAXN];
        for (int i = 0; i < c; ++i) firstRes[i] = -1;

        for (int i = 0, r = 0; i < k; ++i) {
            int l = (unsigned char)s[i];
            if (firstRes[l] == -1) firstRes[l] = r;
            else unite(firstRes[l], r);
            if (++r == d) r = 0;
        }

        int root_label[MAXN];
        for (int r = 0; r < d; ++r) root_label[r] = -1;

        int lab[MAXN];
        int cnt = 0;

        for (int r = 0; r < d; ++r) {
            int root = find(r);
            if (root_label[root] == -1)
                root_label[root] = cnt++;
            lab[r] = root_label[root];
        }

        for (int i = 0, r = 0; i < k; ++i) {
            buf[i] = (unsigned char)lab[r];
            if (++r == d) r = 0;
        }

        int nid = add(buf);
        to[d][sid] = (short)nid;
        return nid;
    }

    void shrink() {
        data.shrink_to_fit();
        classes.shrink_to_fit();
        for (auto& v : to) v.shrink_to_fit();
        hkey.shrink_to_fit();
        hval.shrink_to_fit();
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    vector<int> powm, invpow;
    vector<unique_ptr<Pool>> pools(MAXN);
    vector<int> poolInit(MAXN, -1);

    while (T--) {
        int n;
        ll m;
        cin >> n >> m;

        vector<int> x(n);
        for (int& v : x) cin >> v;

        int mm = (int)(m % MOD);
        if (mm == 0) {
            cout << 0 << '\n';
            continue;
        }

        powm.assign(n + 2, 1);
        invpow.assign(n + 2, 1);
        int invm = (int)mod_pow(mm, MOD - 2);

        for (int i = 1; i <= n + 1; ++i) {
            powm[i] = (ll)powm[i - 1] * mm % MOD;
            invpow[i] = (ll)invpow[i - 1] * invm % MOD;
        }

        int ans = 0;

        for (int k = 1; k <= n; ++k) {
            int cnt = n - k + 1;

            vector<int> ord(cnt);
            iota(ord.begin(), ord.end(), 0);
            sort(ord.begin(), ord.end(), [&](int a, int b) {
                int c = memcmp(x.data() + a, x.data() + b,
                               (size_t)k * sizeof(int));
                return c != 0 ? c < 0 : a < b;
            });

            if (!pools[k]) pools[k] = make_unique<Pool>(k);
            Pool& pool = *pools[k];
            int& init = poolInit[k];

            for (int L = 0; L < cnt;) {
                int R = L + 1;
                while (R < cnt &&
                       memcmp(x.data() + ord[L], x.data() + ord[R],
                              (size_t)k * sizeof(int)) == 0) {
                    ++R;
                }

                int t = R - L;
                if (t == 1) {
                    ans += powm[n];
                    if (ans >= MOD) ans -= MOD;
                    L = R;
                    continue;
                }

                vector<int> occ(ord.begin() + L, ord.begin() + R);
                sort(occ.begin(), occ.end());

                if (init == -1) init = pool.discrete();

                int iloc = init;

                ++epoch;
                preCnt[0] = preCnt[1] = 0;
                for (int p = 0; p < 2; ++p)
                    for (int j = 0; j < t; ++j)
                        activeCnt[p][j] = 0;

                auto addCell = [&](int p, int j, int st, int v) {
                    if (seen[p][j][st] != epoch) {
                        seen[p][j][st] = epoch;
                        dp[p][j][st] = v;
                        active[p][j][activeCnt[p][j]++] = (unsigned short)st;
                    } else {
                        int z = dp[p][j][st] + v;
                        if (z >= MOD) z -= MOD;
                        dp[p][j][st] = z;
                    }
                };

                int ptr = 0;

                for (int j = 0; j < t; ++j) {
                    addCell(1, j, iloc, powm[occ[j] + k]);

                    // 前缀和：occ[i] + k <= occ[j]
                    while (ptr < j && occ[ptr] + k <= occ[j]) {
                        int invLeft = invpow[occ[ptr]];

                        for (int p = 0; p < 2; ++p) {
                            int cnt2 = activeCnt[p][ptr];
                            for (int z = 0; z < cnt2; ++z) {
                                int st = active[p][ptr][z];
                                int val = dp[p][ptr][st];
                                if (!val) continue;

                                int nv = (int)((ll)val * invLeft % MOD);

                                if (preSeen[p][st] != epoch) {
                                    preSeen[p][st] = epoch;
                                    preS[p][st] = nv;
                                    preAct[p][preCnt[p]++] = (unsigned short)st;
                                } else {
                                    int y = preS[p][st] + nv;
                                    if (y >= MOD) y -= MOD;
                                    preS[p][st] = y;
                                }
                            }
                        }
                        ++ptr;
                    }

                    // d >= k
                    if (ptr > 0) {
                        int fac = powm[occ[j] - k];

                        for (int q = 0; q < 2; ++q) {
                            int p = q ^ 1;
                            for (int z = 0; z < preCnt[q]; ++z) {
                                int st = preAct[q][z];
                                int val = preS[q][st];
                                if (!val) continue;

                                ll nv = (ll)val * fac % MOD;
                                if (nv) nv = MOD - nv;
                                addCell(p, j, st, (int)nv);
                            }
                        }
                    }

                    // d < k
                    for (int i = j - 1; i >= 0; --i) {
                        int d = occ[j] - occ[i];
                        if (d >= k) break;

                        for (int q = 0; q < 2; ++q) {
                            int cnt2 = activeCnt[q][i];
                            if (!cnt2) continue;

                            int p = q ^ 1;
                            for (int z = 0; z < cnt2; ++z) {
                                int st = active[q][i][z];
                                int val = dp[q][i][st];
                                if (!val) continue;

                                int nid = pool.to[d][st];
                                if (nid == -1)
                                    nid = pool.go(st, d);

                                // 所有 invpow[merged] 的乘积已抵消
                                ll nv = val;
                                if (nv) nv = MOD - nv;
                                addCell(p, j, nid, (int)nv);
                            }
                        }
                    }
                }

                for (int i = 0; i < t; ++i) {
                    int right = n - (occ[i] + k);
                    int fac = powm[right];

                    for (int parity = 0; parity < 2; ++parity) {
                        int cnt2 = activeCnt[parity][i];
                        for (int z = 0; z < cnt2; ++z) {
                            int st = active[parity][i][z];
                            int corr = invpow[k - pool.classes[st]];
                            ans += (ll)dp[parity][i][st] * fac % MOD * corr % MOD;
                            if (ans >= MOD) ans -= MOD;
                        }
                    }
                }

                L = R;
            }

            pool.shrink();
        }

        cout << ans << '\n';
    }

    return 0;
}
