#include <bits/stdc++.h>
using namespace std;
int to_[100005];
bool vis[100005];
int main(){
    int n; scanf("%d",&n);
    for(int i=1;i<=n;i++) scanf("%d",&to_[i]);
    int cyc=0;
    for(int i=1;i<=n;i++){
        if(vis[i]) continue;
        cyc++;
        int x=i;
        while(!vis[x]){ vis[x]=true; x=to_[x]; }
    }
    printf("%d\n", cyc);
    return 0;
}
