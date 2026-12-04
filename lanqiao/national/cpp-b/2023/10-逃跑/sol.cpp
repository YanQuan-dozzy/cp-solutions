#include<bits/stdc++.h>
using namespace std;
const int N=1e6+5,M=2*N;
int n,m;
double f[N],p;
int h[N],e[M],ne[M],idx;
bool is_jump[N];
int top;
void add(int x,int y){
    e[idx]=y,ne[idx]=h[x],h[x]=idx++;
}
void dfs(int u,int father){
    if(is_jump[u]) top++;
    for(int i=h[u];~i;i=ne[i]){
      int t=e[i];
      if(t==father) continue;
      if(is_jump[u]) f[t]=f[u]+1;
      else f[t]=f[u]+pow(p,top);
      dfs(t,u);
    }
    if(is_jump[u]) top--;
}
int main()
{
    cin>>n>>m>>p;
    memset(h,-1,sizeof h);
    for(int i=1;i<n;i++){
      int x,y;
      cin>>x>>y;
      add(x,y),add(y,x);
    }
    for(int i=1;i<=m;i++){
      int j;
      cin>>j;
      is_jump[j]=true;
    }
    dfs(1,-1);
    double ans=0;
    for(int i=1;i<=n;i++) ans+=f[i];
    printf("%.2lf",ans/n+1);
    return 0; 
}
