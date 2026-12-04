#include <bits/stdc++.h>
using namespace std;
int dist_[105][105];
int dx[4]={-1,1,0,0}, dy[4]={0,0,-1,1};
int main(){
    int n,m; scanf("%d %d",&n,&m);
    memset(dist_,-1,sizeof dist_);
    int t; scanf("%d",&t);
    queue<pair<int,int>> q;
    while(t--){ int r,c; scanf("%d %d",&r,&c); r--; c--; dist_[r][c]=0; q.push({r,c}); }
    int k; scanf("%d",&k);
    while(!q.empty()){
        auto [x,y]=q.front(); q.pop();
        if(dist_[x][y]==k) continue;
        for(int d=0;d<4;d++){
            int nx=x+dx[d], ny=y+dy[d];
            if(nx<0||ny<0||nx>=n||ny>=m) continue;
            if(dist_[nx][ny]!=-1) continue;
            dist_[nx][ny]=dist_[x][y]+1;
            q.push({nx,ny});
        }
    }
    int ans=0;
    for(int i=0;i<n;i++)for(int j=0;j<m;j++) if(dist_[i][j]!=-1) ans++;
    printf("%d\n", ans);
    return 0;
}
