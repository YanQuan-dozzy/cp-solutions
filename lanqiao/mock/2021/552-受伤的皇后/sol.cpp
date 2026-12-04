#include <bits/stdc++.h>
using namespace std;
int n, ans=0;
int colOf[15];   // 第 i 行皇后所在列
void dfs(int r){
    if(r==n){ ans++; return; }
    for(int c=0;c<n;c++){
        bool ok=true;
        for(int pr=0;pr<r;pr++){
            int pc=colOf[pr];
            if(pc==c){ ok=false; break; }
            if(abs(c-pc)==abs(r-pr) && abs(r-pr)<3){ ok=false; break; }  // 斜线距离小于 3 才冲突
        }
        if(!ok) continue;
        colOf[r]=c;
        dfs(r+1);
    }
}
int main(){
    scanf("%d",&n);
    dfs(0);
    printf("%d\n", ans);
    return 0;
}
