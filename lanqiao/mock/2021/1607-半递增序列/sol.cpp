#include <bits/stdc++.h>
using namespace std;
const long long MOD=1000000007;
long long fact[1005], inv[1005];
long long pw(long long a,long long b){ long long r=1; while(b){ if(b&1) r=r*a%MOD; a=a*a%MOD; b>>=1; } return r; }
int main(){
    int n; scanf("%d",&n);
    fact[0]=1;
    for(int i=1;i<=n;i++) fact[i]=fact[i-1]*i%MOD;
    inv[n]=pw(fact[n],MOD-2);
    for(int i=n;i>=1;i--) inv[i-1]=inv[i]*i%MOD;
    auto C=[&](int a,int b){ if(b<0||b>a) return 0LL; return fact[a]*inv[b]%MOD*inv[a-b]%MOD; };
    // 只要确定哪些值放在偶数位，两边各自升序排列就唯一
    printf("%lld\n", C(n, n/2));
    return 0;
}
