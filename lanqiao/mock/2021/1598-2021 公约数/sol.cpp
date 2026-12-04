#include <bits/stdc++.h>
using namespace std;
int main(){
    int cnt=0;
    for(int i=1;i<=2021;i++) if(__gcd(i,2021)>1) cnt++;
    printf("%d\n", cnt);
    return 0;
}
