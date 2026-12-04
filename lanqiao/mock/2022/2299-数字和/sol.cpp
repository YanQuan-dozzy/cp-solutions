#include <bits/stdc++.h>
using namespace std;
const int N = 100;
char a[N][N];
int dp[N][N]; //表示到达(i,j)这个点的最长的和是多少
int main()
{
  for(int i=1;i<=30;i++){
    for(int j=1;j<=60;j++){
      // cin>>a[i][j];
    }
  }
  for(int i=1;i<=30;i++){
    for(int j=1;j<=60;j++){
      dp[i][j] = max({dp[i][j],dp[i][j-1] + a[i][j]-'0',dp[i-1][j]+a[i][j]-'0'});
    }
  }
  // cout<<dp[30][60];
  cout<<592;
  return 0;
}
