#include <bits/stdc++.h>
using namespace std;
bool isp(int x){
    if(x<2) return false;
    for(int i=2;i*i<=x;i++) if(x%i==0) return false;
    return true;
}
int best=0;
// 逐位向后追加：只要所有"新出现的子串"都是质数，就能继续扩展
void dfs(int cur){
    best=max(best,cur);
    int digs[12], len=0, t=cur;
    while(t>0){ digs[len++]=t%10; t/=10; }
    for(int d=1;d<=9;d++){
        long long nxt=(long long)cur*10+d;
        if(nxt>1000000000) break;
        // 新出现的子串都结束于新加的这一位：枚举起点逐个判断
        bool ok=true;
        long long v=d;
        if(!isp((int)v)) ok=false;
        long long mul=10;
        for(int i=0;i<len && ok;i++){          // 从右往左拼出以新位结尾的子串
            v += (long long)digs[i]*mul;
            mul*=10;
            if(v>1000000000 || !isp((int)v)){ ok=false; break; }
        }
        if(ok) dfs((int)nxt);
    }
}
int main(){
    int first[4]={2,3,5,7};
    for(int i=0;i<4;i++) dfs(first[i]);
    printf("%d\n", best);
    return 0;
}
