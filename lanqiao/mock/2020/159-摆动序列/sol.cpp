#include <bits/stdc++.h>
using namespace std;
const int MOD=10000;
int peak[1005], valley[1005], np[1005], nv[1005], sum[1005];
int main(){
    int m,n; scanf("%d %d",&m,&n);
    // peak[v]：长度为 k 的合法序列以 v 结尾且该位是峰（下一项必须更小）
    // valley[v]：以 v 结尾且该位是谷（下一项必须更大）
    for(int v=1;v<=n;v++){ peak[v]=1; valley[v]=0; }
    for(int k=2;k<=m;k++){
        // 新的峰：上一项是谷且更小
        sum[0]=0;
        for(int v=1;v<=n;v++) sum[v]=(sum[v-1]+valley[v])%MOD;
        for(int v=1;v<=n;v++) np[v]=sum[v-1];
        // 新的谷：上一项是峰且更大
        sum[n+1]=0;
        for(int v=n;v>=1;v--) sum[v]=(sum[v+1]+peak[v])%MOD;
        for(int v=1;v<=n;v++) nv[v]=sum[v+1];
        for(int v=1;v<=n;v++){ peak[v]=np[v]; valley[v]=nv[v]; }
    }
    int ans=0;
    for(int v=1;v<=n;v++) ans=(ans+peak[v]+valley[v])%MOD;
    printf("%d\n",ans);
    return 0;
}
