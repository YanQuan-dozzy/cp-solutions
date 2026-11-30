#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct P { ll x, y; bool operator<(const P&o)const{ return x!=o.x?x<o.x:y<o.y; } };
static inline ll cross(const P&a,const P&b,const P&c){return (b.x-a.x)*(c.y-a.y)-(b.y-a.y)*(c.x-a.x);}
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
int rnd(int lo,int hi){return uniform_int_distribution<int>(lo,hi)(rng);}
P applyT(int t,const P&v){ ll x=v.x,y=v.y,nx,ny;
    switch(t){case 0:nx=x;ny=y;break;case 1:nx=-y;ny=x;break;case 2:nx=-x;ny=-y;break;case 3:nx=y;ny=-x;break;
    case 4:nx=x;ny=-y;break;case 5:nx=-x;ny=y;break;case 6:nx=y;ny=x;break;default:nx=-y;ny=-x;break;}
    return P{nx,ny};}
string toString(const vector<P>& p){ string s=to_string(p.size()); for(auto&v:p){ s+=" "+to_string(v.x)+" "+to_string(v.y);} return s; }
void shufflePoly(vector<P>& p, bool allowReverse=true){
    int n=p.size(); int s=rnd(0,n-1); vector<P> q(n);
    for(int i=0;i<n;i++) q[i]=p[(i+s)%n];
    if(allowReverse && (rng()&1)) reverse(q.begin()+1,q.end());
    int t=rnd(0,7); ll ox=rnd(0,100000000), oy=rnd(0,100000000);
    for(int i=0;i<n;i++){ P v=applyT(t,q[i]); q[i]=P{v.x+ox,v.y+oy}; }
    p=q;
}
int main(int argc,char**argv){
    int T=atoi(argv[1]); int mode=atoi(argv[2]); // 0 positive, 1 negative
    if(argc>3) rng.seed(atoi(argv[3]));
    printf("%d\n",T);
    for(int tc=0;tc<T;tc++){
        if(mode==0){
            while(true){
                ll x0=rnd(0,40),y0=rnd(0,40),x1=x0+rnd(1,40),y1=y0+rnd(1,40);
                // two distinct boundary lattice points
                vector<P> bnd;
                for(ll x=x0;x<=x1;x++){ bnd.push_back({x,y0}); bnd.push_back({x,y1}); }
                for(ll y=y0+1;y<y1;y++){ bnd.push_back({x0,y}); bnd.push_back({x1,y}); }
                int i1=rnd(0,bnd.size()-1), i2=rnd(0,bnd.size()-1);
                if(i1==i2) continue;
                P a=bnd[i1], b=bnd[i2];
                // the cut must pass through the interior: the two points must not be on the same edge and line must cross the interior
                // split rectangle vertices by side of line ab, then build the two polygons by walking the rectangle boundary.
                vector<P> rect={{x0,y0},{x1,y0},{x1,y1},{x0,y1}};
                vector<P> A, B;
                // Walk edges; each edge's endpoints classified by sign of cross(a,b,p)
                vector<P> sideP, sideN;
                auto sgn=[&](const P&p){ ll c=cross(a,b,p); return c>0?1:(c<0?-1:0); };
                bool ok=true;
                for(int i=0;i<4;i++){
                    P cur=rect[i], nxt=rect[(i+1)%4];
                    int sc=sgn(cur), sn=sgn(nxt);
                    if(sc>=0) sideP.push_back(cur);
                    if(sc<=0) sideN.push_back(cur);
                    if(sc!=0 && sn!=0 && sc!=sn){
                        // find the boundary point on this edge (a or b). It must be one of them.
                        if((a.x>=min(cur.x,nxt.x)&&a.x<=max(cur.x,nxt.x)&&a.y>=min(cur.y,nxt.y)&&a.y<=max(cur.y,nxt.y)) &&
                           (a.x==cur.x||a.x==nxt.x||a.y==cur.y||a.y==nxt.y) && (cur.x==nxt.x || cur.y==nxt.y)) {
                            // check a lies on this edge's segment: handled by range check since edge is axis-parallel
                        }
                        // compute which of a,b is on this edge
                        auto onSeg=[&](const P&p){ return (cur.x==nxt.x && p.x==cur.x && p.y>min(cur.y,nxt.y)&&p.y<max(cur.y,nxt.y)) ||
                                                     (cur.y==nxt.y && p.y==cur.y && p.x>min(cur.x,nxt.x)&&p.x<max(cur.x,nxt.x)); };
                        if(onSeg(a)){ sideP.push_back(a); sideN.push_back(a); }
                        else if(onSeg(b)){ sideP.push_back(b); sideN.push_back(b); }
                        else ok=false;
                    }
                }
                if(!ok) continue;
                A=sideP; B=sideN;
                if((int)A.size()<3||(int)B.size()<3) continue;
                // ensure both are proper polygons with area > 0
                auto area2=[&](vector<P>&p){ ll s=0; int n=p.size(); for(int i=0;i<n;i++){int j=(i+1)%n; s+=p[i].x*p[j].y-p[j].x*p[i].y;} return s;};
                if(area2(A)==0||area2(B)==0) continue;
                // the cut segment a-b must be inside the rectangle (it is, since both on boundary and rectangle convex)
                shufflePoly(A); shufflePoly(B);
                printf("%s\n%s\n",toString(A).c_str(),toString(B).c_str());
                break;
            }
        } else {
            auto genConvex=[&](){
                while(true){
                    int k=rnd(3,10); set<pair<ll,ll>> st;
                    for(int i=0;i<k;i++){ ll x=rnd(0,20),y=rnd(0,20); st.insert({x,y}); }
                    vector<P> pts; for(auto&s:st) pts.push_back(P{s.first,s.second});
                    if(pts.size()<3) continue;
                    sort(pts.begin(),pts.end()); vector<P> ch;
                    for(int ph=0;ph<2;ph++){ int sz=0; for(auto&p:pts){ while(ch.size()>=sz+2 && cross(ch[ch.size()-2],ch[ch.size()-1],p)<=0) ch.pop_back(); ch.push_back(p);} sz=ch.size(); }
                    if(ch.size()>3) ch.pop_back(); if(ch.size()<3) continue;
                    shufflePoly(ch); return ch; }
            };
            printf("%s\n%s\n",toString(genConvex()).c_str(),toString(genConvex()).c_str());
        }
    }
}
