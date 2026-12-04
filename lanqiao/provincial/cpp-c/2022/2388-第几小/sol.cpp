#include <bits/stdc++.h>
using namespace std;
int n,m;
int a[100005];
vector<int> vals[100005];        // 每个树状数组结点可能出现过的值（排序去重）
vector<int> fw[100005];          // 对应的计数树状数组
struct Op{ int t,x,y,z; };
vector<Op> ops;
void fwAdd(vector<int>&f,int i,int v){ for(;i<(int)f.size();i+=i&-i) f[i]+=v; }
int fwSum(const vector<int>&f,int i){ int s=0; for(;i>0;i-=i&-i) s+=f[i]; return s; }
void pointAdd(int p,int v,int delta){
    for(int i=p;i<=n;i+=i&-i){
        int idx=lower_bound(vals[i].begin(),vals[i].end(),v)-vals[i].begin()+1;
        fwAdd(fw[i], idx, delta);
    }
}
int prefixCnt(int r,int x){      // 前 r 个位置里，值 < x 的个数
    int s=0;
    for(int i=r;i>0;i-=i&-i){
        int idx=lower_bound(vals[i].begin(),vals[i].end(),x)-vals[i].begin();  // < x 的取值个数
        s += fwSum(fw[i], idx);
    }
    return s;
}
int main(){
    scanf("%d",&n);
    for(int i=1;i<=n;i++) scanf("%d",&a[i]);
    scanf("%d",&m);
    // 先把所有操作读进来，才能知道每个位置可能出现哪些值
    vector<vector<int>> posVal(n+1);
    for(int i=1;i<=n;i++) posVal[i].push_back(a[i]);
    for(int q=0;q<m;q++){
        int t; scanf("%d",&t);
        if(t==1){ int x,y; scanf("%d %d",&x,&y); ops.push_back({1,x,y,0}); posVal[x].push_back(y); }
        else { int l,r,p; scanf("%d %d %d",&l,&r,&p); ops.push_back({2,l,r,p}); }
    }
    for(int p=1;p<=n;p++){
        sort(posVal[p].begin(), posVal[p].end());
        posVal[p].erase(unique(posVal[p].begin(), posVal[p].end()), posVal[p].end());
        for(int v: posVal[p])
            for(int i=p;i<=n;i+=i&-i) vals[i].push_back(v);
    }
    for(int i=1;i<=n;i++){
        sort(vals[i].begin(), vals[i].end());
        vals[i].erase(unique(vals[i].begin(), vals[i].end()), vals[i].end());
        fw[i].assign(vals[i].size()+1, 0);
    }
    for(int i=1;i<=n;i++) pointAdd(i, a[i], 1);
    vector<int> out;
    for(auto &op: ops){
        if(op.t==1){
            pointAdd(op.x, a[op.x], -1);
            a[op.x]=op.y;
            pointAdd(op.x, a[op.x], 1);
        } else {
            int v=a[op.z];
            out.push_back(prefixCnt(op.y,v)-prefixCnt(op.x-1,v)+1);
        }
    }
    for(size_t i=0;i<out.size();i++) printf("%d%c", out[i], i+1==out.size()?'\n':' ');
    return 0;
}
