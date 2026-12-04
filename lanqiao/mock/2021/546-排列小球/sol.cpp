#include <bits/stdc++.h>
using namespace std;
int cnt_[3];
unordered_map<long long,long long> memo;
long long f(int a,int b,int c,int last,int len){
    if(a+b+c==0) return 1;
    if(max(max(a,b),c) < len+1) return 0;   // 已经没有更长的同色段可用
    long long key = ((((long long)a*51+b)*51+c)*3+last)*51+len;
    auto it = memo.find(key);
    if(it!=memo.end()) return it->second;
    int have[3]={a,b,c};
    long long res=0;
    for(int nc=0;nc<3;nc++){
        if(nc==last) continue;
        int mx=have[nc];
        for(int L=len+1;L<=mx;L++){
            int na=a, nb=b, ncc=c;
            if(nc==0) na-=L; else if(nc==1) nb-=L; else ncc-=L;
            res += f(na,nb,ncc,nc,L);
        }
    }
    memo[key]=res;
    return res;
}
int main(){
    memo.reserve(1<<20);
    for(int i=0;i<3;i++) scanf("%d",&cnt_[i]);
    long long ans=0;
    for(int c=0;c<3;c++){
        for(int L=1;L<=cnt_[c];L++){
            int a=cnt_[0], b=cnt_[1], cc=cnt_[2];
            if(c==0) a-=L; else if(c==1) b-=L; else cc-=L;
            ans += f(a,b,cc,c,L);
        }
    }
    if(cnt_[0]+cnt_[1]+cnt_[2]==0) ans=1;
    printf("%lld\n", ans);
    return 0;
}
