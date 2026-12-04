#include<bits/stdc++.h>
using namespace std;
const int N = 1e5+5;
int a[N];
int son[30*N][2];
int tot=0;
int cnt[30*N];
//110
//101
//011
//010
//3 5 4
//3 6 7
//5 6 1
//4 7 1

void build(int x,int a)
{
  int e=0;
  cnt[e]+=a;
  for(int i=1;i<=30;i++)
  {
    int k=(x>>(30-i) & 1);
    if(!son[e][k]) son[e][k]=++tot,e=tot;
    else e=son[e][k];
    cnt[e]+=a;
  }
}

int querymx(int x)
{
  int e=0;
  int ans=0;
  for(int i=1;i<=30;i++)
  {
    int k=(x>>(30-i) & 1);
    if(son[e][!k] && cnt[son[e][!k]]) e=son[e][!k],ans=ans | (1<<(30-i));
    else e=son[e][k];
  }
  return ans;
}

int querymi(int x)
{
  int e=0;
  int ans=0;
  for(int i=1;i<=30;i++)
  {
    int k=(x>>(30-i) & 1);
    if(son[e][k] && cnt[son[e][k]]) e=son[e][k];
    else e=son[e][!k],ans=ans | (1<<(30-i));
  }
  return ans;
}

int main(void)
{
  int n;cin>>n;
  int minn=0x3f3f3f3f;
  int maxn=0;
  for(int i=1;i<=n;i++) 
  {
    cin>>a[i];
    build(a[i],1);
  }
  for(int i=1;i<=n;i++)
  {
    build(a[i],-1);
    maxn=max(maxn,querymi(a[i]));
    minn=min(minn,querymx(a[i]));
    build(a[i],1);
  }
  cout<<maxn<<' '<<minn;
  return 0;
}
