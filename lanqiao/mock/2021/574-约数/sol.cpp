#include <bits/stdc++.h>
using namespace std;
int main(){
    int n=2020, cnt=0;
    for(int i=1;i<=n;i++) if(n%i==0) cnt++;
    printf("%d\n", cnt);
    return 0;
}
