#include <bits/stdc++.h>
using namespace std;
int n,m;
char g[305][305];
int dist_[2][305][305];   // 第二维：上一步是否踩在街道(2)上
int dx[4]={-1,1,0,0}, dy[4]={0,0,-1,1};
int main(){
    scanf("%d %d",&n,&m);
    for(int i=0;i<n;i++) scanf("%s", g[i]);
    for(int t=0;t<2;t++)for(int i=0;i<n;i++)for(int j=0;j<m;j++) dist_[t][i][j]=INT_MAX;
    deque<array<int,3>> dq;
    dist_[0][0][0]=0;
    dq.push_front({0,0,0});
    while(!dq.empty()){
        auto cur=dq.front(); dq.pop_front();
        int prev=cur[0], x=cur[1], y=cur[2];
        int d=dist_[prev][x][y];
        for(int k=0;k<4;k++){
            int nx=x+dx[k], ny=y+dy[k];
            if(nx<0||ny<0||nx>=n||ny>=m) continue;
            bool street = (g[nx][ny]=='2');
            if(street && prev==1) continue;    // 不能连续走两个街道
            int nd = d + (street?1:0);
            int np = street?1:0;
            if(nd < dist_[np][nx][ny]){
                dist_[np][nx][ny]=nd;
                if(street) dq.push_back({np,nx,ny});
                else dq.push_front({np,nx,ny});
            }
        }
    }
    int ans=min(dist_[0][n-1][m-1], dist_[1][n-1][m-1]);
    printf("%d\n", ans==INT_MAX? -1: ans);
    return 0;
}
