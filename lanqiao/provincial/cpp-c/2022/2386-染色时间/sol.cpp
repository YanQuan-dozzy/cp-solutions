#include <bits/stdc++.h>
using namespace std;
int n,m;
int t[505][505];
long long dis[505][505];
bool vis[505][505];
int dx[4]={-1,1,0,0}, dy[4]={0,0,-1,1};
int main(){
    scanf("%d %d",&n,&m);
    for(int i=0;i<n;i++)for(int j=0;j<m;j++) scanf("%d",&t[i][j]);
    for(int i=0;i<n;i++)for(int j=0;j<m;j++) dis[i][j]=4e18;
    dis[0][0]=t[0][0];
    // 小根堆 Dijkstra：格子被最早变色的邻居触发
    priority_queue<pair<long long,pair<int,int>>, vector<pair<long long,pair<int,int>>>, greater<>> pq;
    pq.push({dis[0][0], {0,0}});
    while(!pq.empty()){
        auto [d, pos]=pq.top(); pq.pop();
        int bx=pos.first, by=pos.second;
        if(vis[bx][by]) continue;
        vis[bx][by]=true;
        for(int k=0;k<4;k++){
            int nx=bx+dx[k], ny=by+dy[k];
            if(nx<0||ny<0||nx>=n||ny>=m||vis[nx][ny]) continue;
            long long cand=d+t[nx][ny];
            if(cand<dis[nx][ny]){ dis[nx][ny]=cand; pq.push({cand,{nx,ny}}); }
        }
    }
    long long ans=0;
    for(int i=0;i<n;i++)for(int j=0;j<m;j++) ans=max(ans, dis[i][j]);
    printf("%lld\n", ans);
    return 0;
}
