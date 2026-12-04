#include <bits/stdc++.h>
using namespace std;
int a[105][105];
long long dp[105][105];
int main(){
    int n,m; scanf("%d %d",&n,&m);
    for(int i=0;i<n;i++)for(int j=0;j<m;j++) scanf("%d",&a[i][j]);
    const long long NEG=-4e18;
    for(int i=0;i<n;i++)for(int j=0;j<m;j++) dp[i][j]=NEG;
    dp[0][0]=a[0][0];
    for(int i=0;i<n;i++)for(int j=0;j<m;j++){
        if(i==0&&j==0) continue;
        long long best=NEG;
        for(int di=0;di<=3;di++)for(int dj=0;dj<=3-di;dj++){
            if(di==0&&dj==0) continue;
            int x=i-di, y=j-dj;
            if(x<0||y<0) continue;
            if(dp[x][y]==NEG) continue;
            best=max(best, dp[x][y]);
        }
        dp[i][j]=best+a[i][j];
    }
    printf("%lld\n", dp[n-1][m-1]);
    return 0;
}
