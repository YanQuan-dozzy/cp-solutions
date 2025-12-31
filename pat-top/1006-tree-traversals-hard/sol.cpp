#include <bits/stdc++.h>
using namespace std;

int n;
int In[105], Pre[105], Post[105];
int pIn[105][105], pPre[105][105], pPost[105][105];   // [值][前 i 个中的出现次数]

inline int cIn(int v,int l,int r){ return (l>r)?0:pIn[v][r+1]-pIn[v][l]; }
inline int cPre(int v,int l,int r){ return (l>r)?0:pPre[v][r+1]-pPre[v][l]; }
inline int cPost(int v,int l,int r){ return (l>r)?0:pPost[v][r+1]-pPost[v][l]; }

// 以 p 为中序根位置切分：左右子树值集合不交，且都不含根值 v
bool splitOK(int i1,int i2,int p,int p1,int p2,int q1,int q2,int v){
    int k=p-i1;
    for(int x=1;x<=n;++x){
        int L=cIn(x,i1,p-1)+cPre(x,p1+1,p1+k)+cPost(x,q1,q1+k-1);
        int R=cIn(x,p+1,i2)+cPre(x,p1+k+1,p2)+cPost(x,q1+k,q2-1);
        if(L&&R) return false;
        if(v&&x==v&&(L||R)) return false;
    }
    return true;
}

// 返回 -3 无解 / -2 不唯一 / >=0 唯一解的自由节点数
int rec(int i1,int i2,int p1,int p2,int q1,int q2){
    if(i2-i1+1==0) return 0;
    if(Pre[p1]&&Post[q2]&&Pre[p1]!=Post[q2]) return -3;
    int found=-1;
    for(int p=i1;p<=i2;++p){
        int v=In[p];
        if(!v) v=Pre[p1]?Pre[p1]:Post[q2];
        if(Pre[p1]&&Pre[p1]!=v) continue;
        if(Post[q2]&&Post[q2]!=v) continue;
        if(!splitOK(i1,i2,p,p1,p2,q1,q2,v)) continue;
        int k=p-i1;
        int mL=rec(i1,p-1,p1+1,p1+k,q1,q1+k-1);  if(mL==-3) continue;
        int mR=rec(p+1,i2,p1+k+1,p2,q1+k,q2-1);  if(mR==-3) continue;
        if(mL==-2||mR==-2) return -2;
        if(found>=0) return -2;                  // 第二种形状
        found=mL+mR+(v?0:1);
    }
    return (found<0)?-3:found;
}

vector<int> lc,rc,val;
int build(int i1,int i2,int p1,int p2,int q1,int q2){
    if(i2-i1+1==0) return -1;
    for(int p=i1;p<=i2;++p){
        int v=In[p];
        if(!v) v=Pre[p1]?Pre[p1]:Post[q2];
        if(Pre[p1]&&Pre[p1]!=v) continue;
        if(Post[q2]&&Post[q2]!=v) continue;
        if(!splitOK(i1,i2,p,p1,p2,q1,q2,v)) continue;
        int k=p-i1; size_t sz=val.size(); int me=(int)sz;
        lc.push_back(-1); rc.push_back(-1); val.push_back(v);
        int idL=build(i1,p-1,p1+1,p1+k,q1,q1+k-1);
        bool okL=(p-1<i1)||idL!=-1; int idR=-1; bool okR=true;
        if(okL){ idR=build(p+1,i2,p1+k+1,p2,q1+k,q2-1); okR=(p+1>i2)||idR!=-1; }
        if(okL&&okR){ lc[me]=idL; rc[me]=idR; return me; }
        lc.resize(sz); rc.resize(sz); val.resize(sz);
    }
    return -1;
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    if(!(cin>>n)) return 0;
    auto rd=[&](int*a){ for(int i=0;i<n;++i){ string t; cin>>t; a[i]=(t=="-")?0:stoi(t);} };
    rd(In); rd(Pre); rd(Post);

    for(int v=1;v<=n;++v){
        pIn[v][0]=pPre[v][0]=pPost[v][0]=0;
        for(int i=0;i<n;++i){
            pIn[v][i+1] =pIn[v][i] +(In[i]==v);
            pPre[v][i+1]=pPre[v][i]+(Pre[i]==v);
            pPost[v][i+1]=pPost[v][i]+(Post[i]==v);
        }
    }

    int r=rec(0,n-1,0,n-1,0,n-1);
    if(r!=0&&r!=1){ cout<<"Impossible\n"; return 0; }

    int root=build(0,n-1,0,n-1,0,n-1);
    if(root<0){ cout<<"Impossible\n"; return 0; }

    int usedV[105]={0};
    for(int i=0;i<n;++i) if(val[i]) usedV[val[i]]=1;
    int last=0;
    for(int v=1;v<=n;++v) if(!usedV[v]) last=v;
    for(int i=0;i<n;++i) if(!val[i]) val[i]=last;

    vector<int> a1,a2,a3;
    function<void(int)> f1=[&](int u){ if(u<0)return; f1(lc[u]); a1.push_back(val[u]); f1(rc[u]); };
    function<void(int)> f2=[&](int u){ if(u<0)return; a2.push_back(val[u]); f2(lc[u]); f2(rc[u]); };
    function<void(int)> f3=[&](int u){ if(u<0)return; f3(lc[u]); f3(rc[u]); a3.push_back(val[u]); };
    f1(root); f2(root); f3(root);

    vector<int> lv; queue<int> q; q.push(root);
    while(!q.empty()){ int u=q.front(); q.pop(); lv.push_back(val[u]);
        if(lc[u]>=0) q.push(lc[u]); if(rc[u]>=0) q.push(rc[u]); }

    auto pr=[](const vector<int>&v){ for(size_t i=0;i<v.size();++i) cout<<(i?" ":"")<<v[i]; cout<<'\n'; };
    pr(a1); pr(a2); pr(a3); pr(lv);
}
