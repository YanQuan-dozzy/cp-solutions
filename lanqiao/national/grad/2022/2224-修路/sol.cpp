#include <bits/stdc++.h>
using namespace std;
const int inf=1e9+7;
#define int long long
signed main(){
    int n,m;double d;
    cin>>n>>m>>d;
    vector<double> a(n + 2), b(m + 2);
    for (int i = 1; i <= n; i ++) cin >> a[i];
    for (int j = 1; j <= m; j ++) cin >> b[j];
    sort(a.begin() + 1, a.begin() + 1 + n);
    sort(b.begin() + 1, b.begin() + 1 + m);
    vector<vector<vector<double>>>dp(n+2,vector<vector<double>>(m+2,vector<double>(2,INT_MAX)));
    dp[0][0][0]=0;
    for(int i=0;i<=n;i++){
        for(int j=0;j<=m;j++){
            dp[i+1][j][0]=min(min(dp[i][j][0]+(a[i+1]-a[i]),dp[i][j][1]+hypot(b[j] - a[i + 1],d)),dp[i+1][j][0]);
            dp[i][j+1][1]=min(min(dp[i][j][1]+(b[j+1]-b[j]),dp[i][j][0]+hypot(a[i] - b[j + 1],d)),dp[i][j+1][1]);
        }
    }
    cout<<fixed<<setprecision(2)<<min(dp[n][m][0],dp[n][m][1]);
    return 0;
}
