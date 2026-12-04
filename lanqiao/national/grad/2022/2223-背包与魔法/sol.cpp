//01背包 
#include <bits/stdc++.h>
using namespace std;;
const int M=1e4+9;
int dp[M][2];    //容量为j的最大价值 0表示不用魔法 1表示用 
int main()
{
    int n,m,k;cin>>n>>m>>k;
    for(int i=1;i<=n;i++){
        int w,v;cin>>w>>v;
        for(int j=m;j>=w;j--){
            dp[j][0]=max(dp[j][0],dp[j-w][0]+v);
            dp[j][1]=max(dp[j][1],dp[j-w][1]+v);
            if(j>=w+k)dp[j][1]=max(dp[j][1],dp[j-w-k][0]+2*v);
        }
    }
    cout<<max(dp[m][0],dp[m][1])<<'\n';
  return 0;
}
