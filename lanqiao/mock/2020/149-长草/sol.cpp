#include <bits/stdc++.h>
using namespace std;
int n,m,k;
char g[1005][1005];
int dist[1005][1005];
int dx[4]={-1,1,0,0}, dy[4]={0,0,-1,1};
int main(){
    scanf("%d %d",&n,&m);
    for(int i=0;i<n;i++) scanf("%s", g[i]);
    scanf("%d",&k);
    memset(dist,-1,sizeof dist);
    queue<pair<int,int>> q;
    for(int i=0;i<n;i++)for(int j=0;j<m;j++) if(g[i][j]=='g'){ dist[i][j]=0; q.push({i,j}); }
    while(!q.empty()){
        auto [x,y]=q.front(); q.pop();
        if(dist[x][y]==k) continue; // 第 k 个月不再往外扩
        for(int t=0;t<4;t++){
            int nx=x+dx[t], ny=y+dy[t];
            if(nx<0||ny<0||nx>=n||ny>=m) continue;
            if(dist[nx][ny]!=-1) continue;
            dist[nx][ny]=dist[x][y]+1;
            q.push({nx,ny});
        }
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++) putchar(dist[i][j]!=-1? 'g':'.');
        putchar('\n');
    }
    return 0;
}
