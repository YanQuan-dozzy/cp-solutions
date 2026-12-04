#include <bits/stdc++.h>
using namespace std;
int n,m;
int a[100005], cnt_[100005], ccnt[100005], ans[100005];
struct Q{ int l,r,k,id; } q[100005];
int BS;
bool cmp(const Q&A,const Q&B){
    int ba=A.l/BS, bb=B.l/BS;
    if(ba!=bb) return ba<bb;
    return (ba&1)? A.r>B.r : A.r<B.r;   // 奇偶交替，减少右端点来回跑
}
void addv(int v){
    ccnt[cnt_[v]]--;
    cnt_[v]++;
    ccnt[cnt_[v]]++;
}
void delv(int v){
    ccnt[cnt_[v]]--;
    cnt_[v]--;
    ccnt[cnt_[v]]++;
}
int main(){
    scanf("%d",&n);
    for(int i=1;i<=n;i++) scanf("%d",&a[i]);
    scanf("%d",&m);
    for(int i=0;i<m;i++){ scanf("%d %d %d",&q[i].l,&q[i].r,&q[i].k); q[i].id=i; }
    BS=max(1,(int)(n/sqrt(max(1,m)))+1);
    sort(q,q+m,cmp);
    int L=1,R=0;
    for(int i=0;i<m;i++){
        while(R<q[i].r) addv(a[++R]);
        while(L>q[i].l) addv(a[--L]);
        while(R>q[i].r) delv(a[R--]);
        while(L<q[i].l) delv(a[L++]);
        int k=q[i].k;
        ans[q[i].id] = (k<=n? ccnt[k] : 0);
    }
    for(int i=0;i<m;i++) printf("%d\n", ans[i]);
    return 0;
}
