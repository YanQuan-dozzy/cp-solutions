#include <bits/stdc++.h>
using namespace std;
const int MAXN=1005;
short dp[MAXN][MAXN];   // dp[a][b] 前两项为 a,b 的序列数（含自身），mod 1e4
bool hasdp[MAXN][MAXN];
short pref[MAXN][MAXN]; // pref[b][k] = sum_{c<=k} dp[b][c]
bool haspref[MAXN][MAXN];
int n;

short getPref(int b,int k);

short getDp(int a,int b){
    if(hasdp[a][b]) return dp[a][b];
    hasdp[a][b]=true;
    int d=abs(a-b);
    int v = 1;
    if(d>=2) v = (1 + getPref(b, d-1)) % 10000;
    dp[a][b]=(short)v;
    return dp[a][b];
}

short getPref(int b,int k){
    if(k<=0) return 0;
    if(haspref[b][k]) return pref[b][k];
    haspref[b][k]=true;
    pref[b][k]=(short)((getPref(b,k-1)+getDp(b,k))%10000);
    return pref[b][k];
}

int main(){
    scanf("%d",&n);
    int ans=0;
    for(int b=1;b<=n;b++) ans=(ans+getDp(n,b))%10000;
    printf("%d\n",ans);
    return 0;
}
