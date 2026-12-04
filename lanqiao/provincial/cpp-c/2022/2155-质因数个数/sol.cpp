#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
bool isSquare(ll x){
    if(x<0) return false;
    ll r=(ll)sqrtl((long double)x);
    for(ll d=max(0LL,r-2); d<=r+2; d++) if(d>0 && d*d==x) return true;
    return false;
}
int main(){
    ll n; scanf("%lld",&n);
    int cnt=0;
    for(ll p=2; p*p*p<=n && p<=1000000; p++){
        if(n%p==0){
            cnt++;
            while(n%p==0) n/=p;
        }
    }
    // 剩下的部分最多含一个大质数或两个大质数之积
    if(n>1){
        if(isSquare(n)) cnt+=1;
        else {
            // 判断是不是质数：试除到 1e6 已经做过，剩余若为合数必是两个 >1e6 的质数之积
            bool prime=true;
            for(ll p=2;p*p<=n && p<=1000000;p++) if(n%p==0){ prime=false; break; }
            cnt += prime?1:2;
        }
    }
    printf("%d\n", cnt);
    return 0;
}
