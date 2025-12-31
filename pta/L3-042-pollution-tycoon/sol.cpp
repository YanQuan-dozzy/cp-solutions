#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 998244353;

int n;
vector<int> par_, shp, sz;
vector<vector<int>> ch;
int K;                  // number of distinct subtree shapes
vector<int> rep;        // representative vertex of each shape
int pwv[45][45];        // pwv[d][s] = c_d^s mod MOD

static inline ll modpow(ll b, ll e){ ll r=1%MOD; b%=MOD; while(e){ if(e&1) r=r*b%MOD; b=b*b%MOD; e>>=1;} return r; }

// A transition: pick a vertex u inside a current component (all u aggregated by (sz[u], hanging shapes)).
struct Trans { int s; int pathLen; int cnt; int nH; unsigned char h[40]; };
vector<vector<Trans>> trans;

// -------- flat hash map : state (<=40 shape ids, padded) -> offset in arena --------
struct Slot { uint64_t w[5]; int off; };   // off == -1 : empty
struct FlatMap {
    vector<Slot> tab;
    size_t cap, mask, cnt;
    void init(size_t c){
        cap = 1; while(cap < c) cap <<= 1;
        mask = cap-1;
        tab.assign(cap, Slot{{0,0,0,0,0}, -1});
        cnt = 0;
    }
    static inline uint64_t hashk(const uint64_t* w){
        uint64_t h = w[0]*0x9e3779b97f4a7c15ULL;
        h = (h ^ w[1]) * 0xbf58476d1ce4e5b9ULL;
        h = (h ^ w[2]) * 0x94d049bb133111ebULL;
        h = (h ^ w[3]) * 0xd6e8feb86659fd93ULL;
        h = (h ^ w[4]) * 0x9e3779b97f4a7c15ULL;
        return h ^ (h >> 32);
    }
    int find(const uint64_t* w) const {          // >=0 slot index (hit), or negative empty position
        size_t pos = hashk(w) & mask;
        while(tab[pos].off >= 0){
            const Slot &s = tab[pos];
            if(s.w[0]==w[0] && s.w[1]==w[1] && s.w[2]==w[2] && s.w[3]==w[3] && s.w[4]==w[4])
                return (int)pos;
            pos = (pos+1) & mask;
        }
        return -(int)pos-1;
    }
    void insert(const uint64_t* w, int off){
        if((cnt+1)*4 >= cap*3) grow();
        size_t pos = hashk(w) & mask;
        while(tab[pos].off >= 0){
            const Slot &s = tab[pos];
            if(s.w[0]==w[0] && s.w[1]==w[1] && s.w[2]==w[2] && s.w[3]==w[3] && s.w[4]==w[4]) return;
            pos = (pos+1) & mask;
        }
        tab[pos].off = off;
        for(int i=0;i<5;i++) tab[pos].w[i] = w[i];
        cnt++;
    }
private:
    void grow(){
        vector<Slot> old = std::move(tab);
        cap <<= 1; mask = cap-1;
        tab.assign(cap, Slot{{0,0,0,0,0}, -1});
        for(const Slot &s : old){
            if(s.off < 0) continue;
            size_t pos = hashk(s.w) & mask;
            while(tab[pos].off >= 0) pos = (pos+1) & mask;
            tab[pos] = s;
        }
    }
} memo;

vector<int> arena;      // g[0..min(tot,n)] values, contiguous per state

static inline void pack40(const unsigned char* b, int L, uint64_t* w){
    unsigned char buf[40] __attribute__((aligned(8)));
    memcpy(buf, b, L);
    for(int i=L;i<40;i++) buf[i]=63;
    memcpy(w, buf, 40);
}

// Returns offset of the value array G(state, 0..min(tot,n)) inside arena.
// G(state,d) = sum of penalties over all ways to still place days d,d-1,...,1
// using the available forest encoded by the state; G(state,0)=1.
int solve(const unsigned char* st, int L, int tot){
    uint64_t w[5];
    pack40(st, L, w);
    int idx = memo.find(w);
    if(idx >= 0) return memo.tab[idx].off;

    int len = min(tot, n) + 1;
    int off;
    if(len == 1){                       // tot == 0 : empty forest
        off = (int)arena.size();
        arena.push_back(1);
    } else {
        vector<int> g(len, 0);
        g[0] = 1;
        int i=0;
        while(i<L){
            int gid = st[i];
            int j=i; while(j<L && st[j]==gid) j++;
            int m = j-i;                // how many components of this shape are available
            for(const Trans &tr : trans[gid]){
                // new state = (state - one gid) + tr.h  (both sorted -> merge, drop position i)
                unsigned char nm[40];
                int len2=0, a=0, b=0;
                while(a<L && b<tr.nH){
                    if(a==i){ a++; continue; }
                    if(st[a] <= tr.h[b]) nm[len2++]=st[a++];
                    else nm[len2++]=tr.h[b++];
                }
                while(a<L){ if(a==i){a++;continue;} nm[len2++]=st[a++]; }
                while(b<tr.nH){ nm[len2++]=tr.h[b++]; }

                int tot2 = tot - tr.pathLen;
                int off2 = solve(nm, len2, tot2);
                int len2v = min(tot2, n) + 1;
                ll coef = (ll)m * tr.cnt % MOD;
                int upto = min(len-1, len2v);
                const int* pv = &arena[off2];
                for(int d=1; d<=upto; d++){
                    ll add = coef * pwv[d][tr.s] % MOD * pv[d-1] % MOD;
                    int nv = g[d] + (int)add;
                    if(nv >= MOD) nv -= MOD;
                    g[d] = nv;
                }
            }
            i=j;
        }
        off = (int)arena.size();
        arena.insert(arena.end(), g.begin(), g.end());
    }
    memo.insert(w, off);
    return off;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if(!(cin>>n)) return 0;
    par_.assign(n+1,0);
    ch.assign(n+1,{});
    for(int i=2;i<=n;i++) cin>>par_[i];
    vector<ll> c(n+1);
    for(int i=1;i<=n;i++) cin>>c[i];
    for(int i=2;i<=n;i++) ch[par_[i]].push_back(i);

    // subtree sizes (parent index < child index guarantees reverse order works)
    sz.assign(n+1,1);
    for(int i=n;i>=2;i--) sz[par_[i]] += sz[i];

    // canonical ids of isomorphic subtrees
    shp.assign(n+1,-1);
    {
        map<vector<int>,int> mp;
        for(int i=n;i>=1;i--){
            vector<int> key;
            for(int v: ch[i]) key.push_back(shp[v]);
            sort(key.begin(), key.end());
            auto it = mp.find(key);
            int id;
            if(it==mp.end()){ id=(int)mp.size(); mp[key]=id; rep.push_back(i); }
            else id = it->second;
            shp[i]=id;
        }
        K = (int)mp.size();
    }

    for(int d=1; d<=n; d++) for(int s=0; s<=n; s++) pwv[d][s] = (int)modpow(c[d]%MOD, s);

    // build aggregated transitions for every shape
    trans.assign(K, {});
    vector<int> token(n+1,0); int tk=0;
    for(int g=0; g<K; g++){
        int r = rep[g];
        vector<int> nodes;
        { vector<int> stk{r}; while(!stk.empty()){ int u=stk.back(); stk.pop_back(); nodes.push_back(u); for(int v: ch[u]) stk.push_back(v); } }
        map<pair<int,vector<int>>, int> agg;   // (sz[u], hanging shapes) -> number of such u
        for(int u : nodes){
            vector<int> path; int x=u;
            while(true){ path.push_back(x); if(x==r) break; x=par_[x]; }
            tk++;
            for(int p : path) token[p]=tk;
            vector<int> H;
            for(int p : path) for(int v : ch[p]) if(token[v]!=tk) H.push_back(shp[v]);
            sort(H.begin(), H.end());
            agg[make_pair(sz[u], H)] += 1;
        }
        for(auto &kv : agg){
            Trans tr; tr.s = kv.first.first; tr.cnt = kv.second;
            int hsum=0;
            for(int id : kv.first.second) hsum += sz[rep[id]];
            tr.pathLen = sz[r] - hsum;
            tr.nH = (int)kv.first.second.size();
            for(int i=0;i<tr.nH;i++) tr.h[i] = (unsigned char)kv.first.second[i];
            trans[g].push_back(tr);
        }
    }

    memo.init(1<<17);
    arena.reserve(1<<16);

    // initial available forest = root's children subtrees (root is always chosen last)
    unsigned char S0[40]; int L0=0, tot0=0;
    {
        vector<int> v; for(int x: ch[1]) v.push_back(shp[x]); sort(v.begin(), v.end());
        L0=(int)v.size();
        for(int i=0;i<L0;i++) S0[i]=(unsigned char)v[i];
        for(int id:v) tot0 += sz[rep[id]];
    }

    int off0 = solve(S0, L0, tot0);
    ll ans=0;
    for(int k=1;k<=n;k++){                    // root is chosen on day k, penalty c_k^n
        int d = k-1;
        if(d < min(tot0,n)+1)
            ans = (ans + (ll)pwv[k][n] * arena[off0 + d]) % MOD;
    }
    cout << ans%MOD << "\n";
#ifdef INSTR
    cerr << "states=" << memo.cnt << " arena=" << arena.size() << "\n";
#endif
    return 0;
}
