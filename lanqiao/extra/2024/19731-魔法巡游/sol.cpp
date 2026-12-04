#include<bits/stdc++.h>
using namespace std;

int getMask(int n){
  int mask=0;
  while(n){
    int d=n%10;
    if(d==0) mask|=1;
    if(d==2) mask|=2;
    if(d==4) mask|=4;
    n/=10;
  }
  return mask;
}

int main(){
  int n; cin>>n;
  vector<int>a(n),b(n);
  for(int i=0;i<n;++i) cin>>a[i];
  for(int i=0;i<n;++i) cin>>b[i];
  
  const int M=8;
  vector<int>dpA(M),dpB(M);
  
  int ans=0;
  for(int i=0;i<n;++i){
    int m1=getMask(a[i]);
    int m2=getMask(b[i]);

    int cur1=0,best_b=0;
    for(int k=0;k<M;++k){
      if((k&m1)!=0)
        best_b=max(best_b,dpB[k]);
    }
    cur1=best_b+1;

    int cur2=0,best_a=0;
    for(int k=0;k<M;++k){
      if((k&m2)!=0)
        best_a=max(best_a,dpA[k]);
    }
    if(best_a>0) cur2=best_a+1;

    dpA[m1]=max(dpA[m1],cur1);
    dpB[m2]=max(dpB[m2],cur2);
    ans=max({ans,cur1,cur2});
  }
  cout<<ans;
  return 0;
}
