#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll gcd(ll a,ll b){ while(b){ ll t=a%b; a=b; b=t; } return a; }
ll lcm(ll a,ll b){ return a/gcd(a,b)*b; }
int main(){
    ll n,a,b,c; scanf("%lld",&n); scanf("%lld %lld %lld",&a,&b,&c);
    ll ans=n;
    ans -= n/a + n/b + n/c;
    ans += n/lcm(a,b) + n/lcm(a,c) + n/lcm(b,c);
    ans -= n/lcm(lcm(a,b),c);
    printf("%lld\n",ans);
    return 0;
}
