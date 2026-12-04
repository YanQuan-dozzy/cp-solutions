#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int n; ll k;
ll pre_[100005];
int bit[100005];
void upd(int i,int v,int N){ for(;i<=N;i+=i&-i) bit[i]+=v; }
int qry(int i){ int s=0; for(;i>0;i-=i&-i) s+=bit[i]; return s; }
int main(){
    scanf("%d %lld",&n,&k);
    pre_[0]=0;
    for(int i=1;i<=n;i++){ ll x; scanf("%lld",&x); pre_[i]=pre_[i-1]+x; }
    // 区间和是 k 的非负整数倍 <=> 前缀和同余，且右端点前缀和 >= 左端点前缀和
    map<ll, vector<int>> groups;   // 按余数分组，存下标
    for(int i=0;i<=n;i++){
        ll r=pre_[i]%k;
        if(r<0) r+=k;
        groups[r].push_back(i);
    }
    ll ans=0;
    for(auto &g: groups){
        auto &idx=g.second;
        vector<ll> vals;
        for(int i: idx) vals.push_back(pre_[i]);
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        int N=vals.size();
        fill(bit, bit+N+2, 0);
        for(int i: idx){
            int rk=lower_bound(vals.begin(), vals.end(), pre_[i])-vals.begin()+1;
            ans += qry(rk);       // 之前出现过、且前缀和不大于它的
            upd(rk,1,N);
        }
    }
    printf("%lld\n", ans);
    return 0;
}
