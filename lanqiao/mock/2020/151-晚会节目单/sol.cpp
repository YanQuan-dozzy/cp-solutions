#include <bits/stdc++.h>
using namespace std;
int n,m,a[100005];
pair<int,int> tree[400005];   // (最大值, 最左位置)

pair<int,int> better(pair<int,int> A, pair<int,int> B){
    if(A.first!=B.first) return A.first>B.first? A:B;
    return A.second<B.second? A:B;   // 值相同取更靠前的位置，给后面留空间
}
void build(int node,int l,int r){
    if(l==r){ tree[node]={a[l],l}; return; }
    int mid=(l+r)>>1;
    build(node<<1,l,mid);
    build(node<<1|1,mid+1,r);
    tree[node]=better(tree[node<<1],tree[node<<1|1]);
}
pair<int,int> query(int node,int l,int r,int ql,int qr){
    if(ql<=l&&r<=qr) return tree[node];
    int mid=(l+r)>>1;
    if(qr<=mid) return query(node<<1,l,mid,ql,qr);
    if(ql>mid) return query(node<<1|1,mid+1,r,ql,qr);
    return better(query(node<<1,l,mid,ql,qr), query(node<<1|1,mid+1,r,ql,qr));
}
int main(){
    scanf("%d %d",&n,&m);
    for(int i=1;i<=n;i++) scanf("%d",&a[i]);
    build(1,1,n);
    vector<int> ans;
    int last=1;
    for(int i=1;i<=m;i++){
        int hi=n-m+i;              // 第 i 个节目最晚能选到这里
        pair<int,int> p=query(1,1,n,last,hi);
        ans.push_back(p.first);
        last=p.second+1;
    }
    for(int i=0;i<m;i++) printf("%d%c",ans[i], i+1==m?'\n':' ');
    return 0;
}
