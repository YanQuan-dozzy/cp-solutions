#include <bits/stdc++.h>
using namespace std;
int main(){
    int g=__gcd(2020,3030), cnt=0;
    for(int i=1;i<=g;i++) if(g%i==0) cnt++;
    printf("%d\n", cnt);
    return 0;
}
