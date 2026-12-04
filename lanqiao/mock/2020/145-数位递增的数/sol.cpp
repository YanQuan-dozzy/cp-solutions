#include <bits/stdc++.h>
using namespace std;
int main(){
    int n; scanf("%d",&n);
    int cnt=0;
    for(int i=1;i<=n;i++){
        int x=i, last=10; bool ok=true;
        while(x){
            int d=x%10;
            if(d>last){ ok=false; break; }
            last=d; x/=10;
        }
        if(ok) cnt++;
    }
    printf("%d\n",cnt);
    return 0;
}
