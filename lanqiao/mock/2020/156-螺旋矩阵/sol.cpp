#include <bits/stdc++.h>
using namespace std;
int main(){
    int n,m,r,c; scanf("%d %d",&n,&m); scanf("%d %d",&r,&c);
    int top=0,left=0,bot=n-1,rig=m-1;
    long long val=0;
    while(top<=bot && left<=rig){
        for(int j=left;j<=rig;j++){ val++; if(top==r-1&&j==c-1){ printf("%lld\n",val); return 0; } }
        top++;
        for(int i=top;i<=bot;i++){ val++; if(i==r-1&&rig==c-1){ printf("%lld\n",val); return 0; } }
        rig--;
        if(top<=bot){
            for(int j=rig;j>=left;j--){ val++; if(bot==r-1&&j==c-1){ printf("%lld\n",val); return 0; } }
            bot--;
        }
        if(left<=rig){
            for(int i=bot;i>=top;i--){ val++; if(i==r-1&&left==c-1){ printf("%lld\n",val); return 0; } }
            left++;
        }
    }
    return 0;
}
