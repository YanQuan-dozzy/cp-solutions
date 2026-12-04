#include <bits/stdc++.h>
using namespace std;
int main(){
    int cnt=0;
    for(int i=1;i<=2019;i++){
        int x=i; bool has=false;
        while(x){ if(x%10==9){ has=true; break; } x/=10; }
        if(has) cnt++;
    }
    printf("%d\n",cnt);
    return 0;
}
