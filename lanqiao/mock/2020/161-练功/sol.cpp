#include <bits/stdc++.h>
using namespace std;
int n,m; double d;
vector<pair<int,int>> off;
int tx,ty;
inline int heur(int x,int y){
    double dx=tx-x, dy=ty-y;
    double dist=sqrt(dx*dx+dy*dy);
    int k=(int)ceil(dist/d - 1e-9);
    return k<0?0:k;
}
struct Node{
    int f,g,id;
    bool operator<(const Node&o) const{
        if(f!=o.f) return f>o.f;   // f 小的先出
        return g<o.g;              // f 相同，走得更远的先出（贪心下潜）
    }
};
int main(){
    scanf("%d %d",&n,&m);
    scanf("%lf",&d);
    int R=(int)floor(d+1e-9);
    for(int dx=-R;dx<=R;dx++)for(int dy=-R;dy<=R;dy++){
        if(dx==0&&dy==0) continue;
        if((double)dx*dx+(double)dy*dy <= d*d+1e-9) off.push_back({dx,dy});
    }
    sort(off.begin(),off.end(),[](const pair<int,int>&A,const pair<int,int>&B){
        return A.first*A.first+A.second*A.second > B.first*B.first+B.second*B.second;
    });
    tx=n-1; ty=m-1;
    vector<int> best((size_t)n*m, INT_MAX);
    priority_queue<Node> pq;
    best[0]=0;
    pq.push({heur(0,0),0,0});
    while(!pq.empty()){
        Node cur=pq.top(); pq.pop();
        if(cur.g!=best[cur.id]) continue;
        int x=cur.id/m, y=cur.id%m;
        if(x==tx&&y==ty){ printf("%d\n",cur.g); return 0; }
        int ng=cur.g+1;
        for(auto &o: off){
            int nx=x+o.first, ny=y+o.second;
            if(nx<0||ny<0||nx>=n||ny>=m) continue;
            int nid=nx*m+ny;
            if(ng<best[nid]){
                best[nid]=ng;
                pq.push({ng+heur(nx,ny),ng,nid});
            }
        }
    }
    printf("-1\n");
    return 0;
}
