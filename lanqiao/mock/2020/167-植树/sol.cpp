#include <bits/stdc++.h>
using namespace std;
int n;
long long X[35], Y[35], R[35];
long long wgt[35];
int conflict[35];   // 位掩码：与 i 冲突（含 i 自己）
long long best=0;
void dfs(int cand, int startIdx, long long cur){
    // 上界：当前 + 候选里剩余权值和
    long long ub=cur;
    for(int v=startIdx; v<n; v++) if(cand>>v&1) ub+=wgt[v];
    if(ub<=best) return;
    if(cand==0){ best=max(best,cur); return; }
    // 取候选里第一个点
    int v=__builtin_ctz((unsigned)cand);
    int rest=cand & ~(1<<v);
    // 分支 1：不选 v
    dfs(rest, v+1, cur);
    // 分支 2：选 v
    dfs(rest & ~conflict[v], v+1, cur+wgt[v]);
}
int main(){
    scanf("%d",&n);
    for(int i=0;i<n;i++){ scanf("%lld %lld %lld",&X[i],&Y[i],&R[i]); wgt[i]=R[i]*R[i]; }
    for(int i=0;i<n;i++){
        conflict[i] |= 1<<i;
        for(int j=0;j<n;j++) if(i!=j){
            long long dx=X[i]-X[j], dy=Y[i]-Y[j];
            long long d2=dx*dx+dy*dy;
            long long s=R[i]+R[j];
            if(d2 < s*s) conflict[i] |= 1<<j;   // 严格相交才算冲突，相切不算
        }
    }
    dfs((1<<n)-1, 0, 0);
    printf("%lld\n",best);
    return 0;
}
