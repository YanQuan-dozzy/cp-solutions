#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=1000000007LL;
ll n;
ll s2(ll x){   // 1^2+...+x^2 mod MOD
    if(x<=0) return 0;
    ll a=x, b=x+1, c=2*x+1;
    // 除以 6 之前分别取模，用乘法逆元
    auto inv=[](ll v){ ll r=1,e=MOD-2; v%=MOD; while(e){ if(e&1) r=r*v%MOD; v=v*v%MOD; e>>=1; } return r; };
    return ((a%MOD)*(b%MOD)%MOD)*(c%MOD)%MOD*inv(6)%MOD;
}
int main(){
    scanf("%lld",&n);
    ll ans=0;
    for(ll l=1,r; l<=n; l=r+1){
        ll v=n/l;
        r=n/v;
        ans = (ans + v%MOD * ((s2(r)-s2(l-1)+MOD)%MOD)) % MOD;
    }
    printf("%lld\n", ans);
    return 0;
}
