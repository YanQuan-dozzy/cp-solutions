#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=1000000007LL;
ll exact_[500][2];   // 滚动：exact(k, s) = 把 s 拆成恰好 k 个正整数之和的方案数
int main(){
    int n,m; scanf("%d %d",&n,&m);
    // 每个集合 A（k 个互不相同的正整数，和为 m）对应 2^(k-1) 个序列
    // 互不相同 → 令 d_i 递增，等价于把 m - k(k-1)/2 拆成恰好 k 个正整数
    vector<ll> prevRow(m+1,0), curRow(m+1,0);
    // k=0: exact(0,0)=1
    prevRow[0]=1;
    ll ans=0, pw=1;   // 2^(k-1)
    for(int k=1;k<=n && (ll)k*(k-1)/2<=m;k++){
        ll target=m-(ll)k*(k-1)/2;
        // 计算 exact(k, s) 的整行：q(k,s)=q(k-1,s-1)+q(k,s-k)
        fill(curRow.begin(), curRow.end(), 0);
        for(int s=1;s<=target;s++){
            ll v=0;
            if(s-1>=0) v+=prevRow[s-1];
            if(s-k>=0) v+=curRow[s-k];
            curRow[s]=v%MOD;
        }
        ans = (ans + curRow[target]%MOD * pw) % MOD;
        if(k>=1) pw = pw*2%MOD;
        prevRow.swap(curRow);
    }
    printf("%lld\n", ans);
    return 0;
}
