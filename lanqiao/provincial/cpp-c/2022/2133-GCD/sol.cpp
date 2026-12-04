#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    ll a,b; scanf("%lld %lld",&a,&b);
    if(a>b) swap(a,b);
    ll d=b-a;               // gcd(a+k,b+k) | (b-a)，取最大的 d
    ll k=(d - a%d)%d;       // 让 a+k 是 d 的倍数
    if(k==0) k=d;           // k 必须是正整数
    printf("%lld\n", k);
    return 0;
}
