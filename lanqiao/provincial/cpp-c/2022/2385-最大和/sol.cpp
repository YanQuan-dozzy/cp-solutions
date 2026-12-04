#include <bits/stdc++.h>
using namespace std;
int spf[10005];
void initSieve(int n){
    for(int i=2;i<=n;i++) if(!spf[i]) for(int j=i;j<=n;j+=i) if(!spf[j]) spf[j]=i;
}
int D(int x){ return x==1?1:spf[x]; }
int a[10005];
long long dp[10005];
int main(){
    int n; scanf("%d",&n);
    for(int i=1;i<=n;i++) scanf("%d",&a[i]);
    initSieve(n);
    for(int i=1;i<=n;i++) dp[i]=-4e18;
    dp[1]=a[1];
    for(int p=1;p<=n;p++){
        if(dp[p]==(long long)-4e18) continue;
        int step=D(n-p);
        for(int nx=p+1; nx<=n && nx<=p+step; nx++)
            dp[nx]=max(dp[nx], dp[p]+a[nx]);
    }
    printf("%lld\n", dp[n]);
    return 0;
}
