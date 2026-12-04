#include <bits/stdc++.h>
using namespace std;
int n,m;
const int N=2005;
typedef pair<int,int> PII;
int d[]={1,-1,0,0};
int s[]={0,0,1,-1};
vector<PII>a[N][N];//记录传送门
int dist[N][N];//记录距离
queue<PII>q;
double ans=0;
void bfs(){
  while(!q.empty()){
    int x=q.front().first;
    int y=q.front().second;
    q.pop();
    ans+=dist[x][y]-1;
    for(int i=0;i<4;++i){
      if(!a[x][y].empty()){//处理传送门
      for(auto it:a[x][y]){
        int as=it.first;
        int bs=it.second;
        if(dist[as][bs]){
          continue;
        }
        dist[as][bs]=dist[x][y]+1;
        q.push({as,bs});
      }
    }
      int xx=x+d[i];
      int yy=y+s[i];
      if(xx<1||xx>n||yy<1||yy>n||dist[xx][yy]){
        continue;
      }
      dist[xx][yy]=dist[x][y]+1;
      q.push({xx,yy});
    }
  }
  return;
}
int main()
{
  // 请在此输入您的代码
  ios::sync_with_stdio(false);
  cin.tie(0);
  cin>>n>>m;
  for(int i=1;i<=m;++i){
    int x1,x2,d1,d2;
    cin>>x1>>d1>>x2>>d2;
    a[x1][d1].push_back({x2,d2});//双向边
    a[x2][d2].push_back({x1,d1});
  }
  dist[n][n]=1;
  q.push({n,n});
  bfs();
  printf("%.2lf\n",ans/(n*n));
  return 0;
}
