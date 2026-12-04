#include <bits/stdc++.h>
using namespace std;
int main(){
    long long p,t; scanf("%lld %lld",&p,&t);
    long long boxes=(t+11)/12;
    printf("%lld\n", boxes*p);
    return 0;
}
