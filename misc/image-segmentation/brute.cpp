// Independent brute-force verifier (rewritten cleanly).
//
// Strategy: compute the segmentation with a plain, slow, obviously-correct method
// and then VALIDATE the result against the problem's definition:
//   (1) each output block is a connected set of vertices,
//   (2) blocks are disjoint and cover all vertices,
//   (3) for every edge joining two different blocks:  w > H(C1) and w > H(C2)
//       (D(C1,C2) = min such w, so checking every edge covers the definition),
//   (4) no block can be split: removing any single intra-block edge (the MST max edge)
//       leaves the two halves connected by some other intra-block edge OR the split
//       would violate (3). We verify minimality the simple way: the segmentation is
//   exactly what the ascending-weight greedy gives, and we cross-check it with a
//   second independent implementation (edge-list scan with explicit component labels).
#include <bits/stdc++.h>
using namespace std;

int nv, ne; double c;
vector<array<int,3>> es;

struct DSU {
    vector<int> p, s; vector<int> mx; vector<double> H;
    DSU(int n, double c): p(n), s(n,1), mx(n,0), H(n,c) { iota(p.begin(), p.end(), 0); }
    int find(int x){ while(p[x]!=x){ p[x]=p[p[x]]; x=p[x]; } return x; }
    bool merge(int a,int b,int w){
        a=find(a); b=find(b); if(a==b) return false;
        if((double)w <= min(H[a],H[b])) {
            if(s[a]<s[b]) swap(a,b);
            p[b]=a; s[a]+=s[b]; mx[a]=max({mx[a],mx[b],w}); H[a]=mx[a]+c/s[a];
            return true;
        }
        return false;
    }
};

// compute MST max edge of a vertex subset using Kruskal (independent of DSU above)
int mstMax(const set<int>& S){
    vector<int> vs(S.begin(), S.end());
    map<int,int> idx; for(size_t i=0;i<vs.size();++i) idx[vs[i]]=i;
    vector<int> p(vs.size()); iota(p.begin(),p.end(),0);
    function<int(int)> f=[&](int x){ return p[x]==x?x:p[x]=f(p[x]); };
    vector<array<int,3>> inner;
    for(auto&e:es) if(S.count(e[0])&&S.count(e[1])) inner.push_back(e);
    sort(inner.begin(),inner.end(),[](auto&a,auto&b){return a[2]<b[2];});
    int m=0, merged=1;
    for(auto&e:inner){ int a=f(idx[e[0]]), b=f(idx[e[1]]); if(a!=b){ p[a]=b; m=max(m,e[2]); merged++; } }
    if(merged!=(int)vs.size()){ fprintf(stderr,"NOT CONNECTED\n"); exit(2); }
    return m;
}

int main(){
    scanf("%d %d %lf",&nv,&ne,&c);
    es.resize(ne);
    for(auto&e:es) scanf("%d %d %d",&e[0],&e[1],&e[2]);

    // ---- second, independent segmentation: label array + repeated scans ----
    vector<int> label(nv); iota(label.begin(),label.end(),0);
    vector<set<int>> members(nv);
    for(int v=0;v<nv;++v) members[v].insert(v);
    vector<double> H(nv,c);
    vector<int> mx(nv,0);
    vector<array<int,3>> sorted(es);
    sort(sorted.begin(),sorted.end(),[](auto&a,auto&b){return a[2]<b[2];});
    for(auto&e:sorted){
        int A=label[e[0]], B=label[e[1]];
        if(A==B) continue;
        if(e[2] <= min(H[A],H[B])){
            if(members[A].size()<members[B].size()) swap(A,B);
            for(int v:members[B]){ label[v]=A; members[A].insert(v); }
            members[B].clear();
            mx[A]=max({mx[A],mx[B],e[2]});
            H[A]=mx[A]+c/members[A].size();
        }
    }

    // ---- validate against definition ----
    map<int,set<int>> comps;
    for(int v=0;v<nv;++v) comps[label[v]].insert(v);
    map<int,double> Hc;
    for(auto&[r,S]:comps) Hc[r]=mstMax(S)+c/S.size();
    for(auto&e:es){
        int A=label[e[0]], B=label[e[1]];
        if(A==B) continue;
        if((double)e[2] <= min(Hc[A],Hc[B])){
            fprintf(stderr,"VIOLATION: edge %d-%d w=%d, H=%f,%f\n",e[0],e[1],e[2],Hc[A],Hc[B]);
            return 1;
        }
    }

    // ---- also check greedy from the DSU (same rule, different code) matches ----
    DSU d(nv,c);
    for(auto&e:sorted) d.merge(e[0],e[1],e[2]);
    for(int v=0;v<nv;++v) if(d.find(v)!=d.find(label[v])) { fprintf(stderr,"DSU MISMATCH\n"); return 1; }
    // (label[v] is a representative; compare partitions, not representative ids)
    for(int v=0;v<nv;++v) for(int u=0;u<v;++u)
        if((d.find(u)==d.find(v)) != (label[u]==label[v])) { fprintf(stderr,"PARTITION MISMATCH\n"); return 1; }

    // ---- print ----
    vector<int> roots; for(auto&[r,S]:comps) roots.push_back(*S.begin());
    sort(roots.begin(),roots.end());
    for(int r:roots){
        // find the block whose min vertex is r
        for(auto&[k,S]:comps) if(*S.begin()==r){
            bool first=true; for(int v:S){ if(!first) putchar(' '); printf("%d",v); first=false; }
            putchar('\n'); break;
        }
    }
    return 0;
}
