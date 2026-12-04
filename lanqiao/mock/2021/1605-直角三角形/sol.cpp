#include <bits/stdc++.h>
using namespace std;
int main(){
    long long a[3]; scanf("%lld %lld %lld",&a[0],&a[1],&a[2]);
    sort(a,a+3);
    printf("%s\n", (a[0]*a[0]+a[1]*a[1]==a[2]*a[2])?"YES":"NO");
    return 0;
}
