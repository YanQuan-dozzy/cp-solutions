#include <bits/stdc++.h>
using namespace std;
int main(){
    int n; scanf("%d",&n);
    int cnt=0;
    for(int i=1;i<=n;i++){
        int x=i; bool ok=true;
        while(x){ if(x%10==2){ ok=false; break; } x/=10; }
        if(ok) cnt++;
    }
    printf("%d\n",cnt);
    return 0;
}
