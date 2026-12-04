#include <bits/stdc++.h>
using namespace std;
int g[105][105];
int main(){
    int n,m; scanf("%d %d",&n,&m);
    for(int i=0;i<n;i++)for(int j=0;j<m;j++) scanf("%d",&g[i][j]);
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            long long s=0; int c=0;
            for(int di=-1;di<=1;di++)for(int dj=-1;dj<=1;dj++){
                int x=i+di, y=j+dj;
                if(x<0||y<0||x>=n||y>=m) continue;
                s+=g[x][y]; c++;
            }
            printf("%lld%c", s/c, j+1==m?'\n':' ');
        }
    }
    return 0;
}
