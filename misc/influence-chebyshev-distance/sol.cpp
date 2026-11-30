#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static char ibuf[1 << 20];
static int ilen = 0, ipos = 0;

static inline int gc() {
    if (ipos >= ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}

static inline ll readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    ll x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return neg ? -x : x;
}

// sum_{i=0}^{t} i^2
static inline ll ssq(ll t) { return t * (t + 1) * (2 * t + 1) / 6; }
// sum_{i=a}^{b} i  (a<=b)
static inline ll s1(ll a, ll b) { return (a + b) * (b - a + 1) / 2; }

// P(u,v) = sum_{t=0}^{T} min(u,t)*min(v,t), 其中 0<=u,v<=T
static ll P(ll u, ll v, ll T) {
    if (u > v) swap(u, v);
    ll res = ssq(u);                 // t=0..u: t*t
    res += u * s1(u + 1, v);         // t=u+1..v: u*t
    res += u * v * (T - v);          // t=v+1..T: u*v
    return res;
}

// M(x) = sum_{t=0}^{T} min(x,t), 0<=x<=T
static inline ll M(ll x, ll T) { return x * (x + 1) / 2 + x * (T - x); }

int main() {
    ll n = readInt(), m = readInt();
    ll nm = n * m;
    vector<ll> s((size_t)nm);
    for (ll k = 0; k < nm; ++k) s[(size_t)k] = readInt();

    string out;
    out.reserve((size_t)nm * 20);

    char tmp[24];
    for (ll i = 0; i < n; ++i) {
        ll L = i, R = n - 1 - i;
        for (ll j = 0; j < m; ++j) {
            ll Lc = j, Rc = m - 1 - j;
            ll T = max(max(L, R), max(Lc, Rc));
            ll Nt = T + 1;

            // sum_{t=0}^{T} f(t)*g(t)，其中 f=1+min(L,t)+min(R,t)，g 为列方向
            ll sumfg = Nt
                     + M(L, T) + M(R, T) + M(Lc, T) + M(Rc, T)
                     + P(L, Lc, T) + P(L, Rc, T) + P(R, Lc, T) + P(R, Rc, T);

            ll distSum = Nt * nm - sumfg;      // 到所有国家的距离总和 D(i,j)
            ll ans = s[(size_t)(i * m + j)] * distSum;

            // 快速输出整数
            int p = 0;
            if (ans == 0) tmp[p++] = '0';
            else { ll x = ans; while (x) { tmp[p++] = char('0' + x % 10); x /= 10; } }
            while (p) out.push_back(tmp[--p]);
            out.push_back(j + 1 == m ? '\n' : ' ');
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
