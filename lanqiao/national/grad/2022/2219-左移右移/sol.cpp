#include <bits/stdc++.h>
using namespace std;
int xq,n,dq,m;
struct cun{
  int zhi;
  int quan;
  bool operator<(const cun &a)const{
    return quan<a.quan;
  }
}b[200005];
int main(){
  cin>>n>>m;
  for (int i=1;i<=n;i++)b[i].zhi=b[i].quan=i;
  xq=1,dq=n;
  for (int i=1;i<=m;i++){
    char x;
    int y;
    getchar();
    cin>>x>>y;
    b[y].quan=x=='L'?(--xq):(++dq);
  }
  sort(b+1,b+1+n);
  for (int i=1;i<=n;i++){
    if (i!=1) cout<<' ';
    cout<<b[i].zhi;
  }
  return 0;
}
