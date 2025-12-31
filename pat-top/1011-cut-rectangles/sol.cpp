#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct P { ll x, y; };

static inline ll cross(const P&a, const P&b, const P&c){
    return (b.x-a.x)*(c.y-a.y) - (b.y-a.y)*(c.x-a.x);
}
static inline P sub(const P&a, const P&b){ return P{a.x-b.x, a.y-b.y}; }
static inline P add(const P&a, const P&b){ return P{a.x+b.x, a.y+b.y}; }
static inline ll dot(const P&a, const P&b){ return a.x*b.x + a.y*b.y; }

static ll area2(const vector<P>& p){
    ll s=0; int n=(int)p.size();
    for(int i=0;i<n;i++){ int j=(i+1)%n; s += p[i].x*p[j].y - p[j].x*p[i].y; }
    return s;
}
static void makeCCW(vector<P>& p){ if(area2(p)<0) reverse(p.begin(), p.end()); }

// strictly convex CCW check (input guarantees no 3 consecutive collinear vertices)
static bool convexCCW(const vector<P>& p){
    int n=(int)p.size();
    if(n<3) return false;
    for(int i=0;i<n;i++){
        if(cross(p[(i+n-1)%n], p[i], p[(i+1)%n]) <= 0) return false;
    }
    return true;
}

// remove duplicate consecutive vertices and straight-through collinear vertices.
// returns empty vector if a reversal (spike) is found or the polygon degenerates.
static vector<P> simplify(const vector<P>& in){
    vector<P> q;
    for(auto& v : in){
        if(!q.empty() && q.back().x==v.x && q.back().y==v.y) continue;
        q.push_back(v);
    }
    while((int)q.size()>1 && q.front().x==q.back().x && q.front().y==q.back().y) q.pop_back();
    bool changed=true;
    while(changed){
        changed=false;
        int m=(int)q.size();
        if(m<3) break;
        vector<P> r;
        for(int i=0;i<m;i++){
            P a=q[(i+m-1)%m], b=q[i], c=q[(i+1)%m];
            if(cross(a,b,c)==0){
                if(dot(sub(b,a),sub(c,b)) < 0) return {};   // spike / reversal -> invalid
                changed=true;                                // drop b (straight through)
            } else r.push_back(b);
        }
        q.swap(r);
    }
    if((int)q.size()<3) return {};
    return q;
}

// merged polygon must be an axis-parallel rectangle whose area equals the sum of both pieces
static bool isRect(const vector<P>& mg, ll needArea2){
    vector<P> p = simplify(mg);
    if((int)p.size()!=4) return false;
    for(int i=0;i<4;i++){
        P a=p[(i+3)%4], b=p[i], c=p[(i+1)%4];
        if(cross(a,b,c)<=0) return false;      // convex left turn
        P u=sub(b,a), v=sub(c,b);
        if(dot(u,v)!=0) return false;          // exactly 90 degrees
        if(u.x!=0 && u.y!=0) return false;     // edge parallel to an axis
    }
    return area2(p)==needArea2;
}

static P applyT(int t, const P& v){
    ll x=v.x, y=v.y, nx, ny;
    switch(t){
        case 0: nx=x;    ny=y;    break;   // identity
        case 1: nx=-y;   ny=x;    break;   // rot 90 CCW
        case 2: nx=-x;   ny=-y;   break;   // rot 180
        case 3: nx=y;    ny=-x;   break;   // rot 270
        case 4: nx=x;    ny=-y;   break;   // mirror x-axis
        case 5: nx=-x;   ny=y;    break;   // mirror y-axis
        case 6: nx=y;    ny=x;    break;   // mirror y=x
        default: nx=-y;  ny=-x;   break;   // mirror y=-x
    }
    return P{nx,ny};
}

int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    while(N--){
        int k;
        vector<P> p, q;
        scanf("%d",&k);
        p.resize(k);
        for(int i=0;i<k;i++) scanf("%lld %lld",&p[i].x,&p[i].y);
        scanf("%d",&k);
        q.resize(k);
        for(int i=0;i<k;i++) scanf("%lld %lld",&q[i].x,&q[i].y);

        makeCCW(p); makeCCW(q);

        bool ans=false;
        if(convexCCW(p) && convexCCW(q)){
            int n=(int)p.size(), m=(int)q.size();
            ll need = area2(p) + area2(q);
            for(int t=0;t<8 && !ans;t++){
                vector<P> qt(m);
                for(int i=0;i<m;i++) qt[i]=applyT(t,q[i]);
                makeCCW(qt);
                for(int i=0;i<n && !ans;i++){
                    P a=p[i], b=p[(i+1)%n];
                    P ab=sub(b,a);
                    for(int j=0;j<m && !ans;j++){
                        P c=qt[j], d=qt[(j+1)%m];
                        // glued q-edge (traversed d->c) must equal p-edge a->b
                        if(sub(c,d).x==ab.x && sub(c,d).y==ab.y){
                            P off=sub(a,d);           // translation aligning d onto a
                            vector<P> mg;
                            mg.reserve(n+m);
                            for(int x=1;x<=n;x++) mg.push_back(p[(i+x)%n]);
                            for(int x=2;x<=m-1;x++) mg.push_back(add(qt[(j+x)%m],off));
                            if(isRect(mg,need)) ans=true;
                        }
                    }
                }
            }
        }
        printf(ans?"YES\n":"NO\n");
    }
    return 0;
}
