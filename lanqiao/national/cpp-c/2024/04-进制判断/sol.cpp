#include <bits/stdc++.h>
using namespace std;

long long zhuan(string s,int base){
  long long res=0;
  int n=s.size(),maxn=0;

  for(int i=0;i<n;i++){
    maxn=max(maxn,s[i]>=65 ? s[i]-55 : s[i]-48);
  }
  if(maxn>base-1)     return 1e17+189;

  for(int i=0;i<n;i++){
    if(s[i]<65)     res=res*base+s[i]-'0';
    else            res=res*base+s[i]-'A'+10;
    if(res>1e11+10)     break;
  }
  
  return res;
}

int main()
{
  int n;
  cin >> n;
  for(int i=1;i<=n;i++){
    string A;
    long long B,A2;
    cin >> A >> B;
    int cnt=0;
    long long ans = -1;
    for(int base=2;base<=16;base<<=1){
      A2=zhuan(A,base);
      if(A2<=B)   {cnt++;ans=A2;}
    }
    if(cnt==1){
      cout << ans << '\n';
    }else{
      cout << -1 << '\n';
    }
  }

  return 0;
}
