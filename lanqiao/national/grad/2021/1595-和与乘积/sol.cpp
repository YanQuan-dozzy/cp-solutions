#include <iostream>
#include <algorithm>
using namespace std;
const int N=200010;
typedef long long ll;
ll a[N],s[N],c[N];
int f[N];
int l[N],r[N];
int n;
int main()
{
  cin>>n;
  for(int i=1;i<=n;i++){
  cin>>a[i];
  s[i]=s[i-1]+a[i];
  }
  int ans=0;
  int cnt=0;
  for(int i=1;i<=n;i++)
  {
    if(a[i]>1)
    {
      c[++cnt]=a[i];
      f[cnt]=i;
    }
    else ans++;
  }
  int now=0;
  for(int i=1;i<=n;i++)
  {
    if(a[i]==1){
      l[i]=now;
      now++;
    }
    else{
      l[i]=now;
      now=0;
    }
  }
  now=0;
  for(int i=n;i;i--)
  {
    if(a[i]==1){
      r[i]=now++;
    }
    else{
      r[i]=now;
      now=0;
    }
  }
  
  ll maxn=s[n]+1;
     for(int i=1;i<=cnt;i++){
        ll cc=1;
        for(int j=i;j<=cnt;j++){
            cc*=c[j];
            if(cc>=maxn)break;
            int lb=f[i];
            int rb=f[j];
            ll ss=s[rb]-s[lb-1];
            ll del=cc-ss;
            if(del==0){
                ans++;
            }
            else if(del>0&&del<=l[lb]+r[rb]){//可以通过添1达到乘积等于和的条件
                int xx=min(del,(ll)l[lb]);//左边最多只需要del个1
                int yy=min(del,(ll)r[rb]);//右边同理
                ans+=xx+yy-del+1;//xx+yy==del时只能有一种匹配法，那么多1就增加一种，最大多del种
            }
        }
    }
   cout<<ans<<endl;
   return 0;
}
