#include<bits/stdc++.h>
using namespace std;
using ll=long long;
const ll N=1e6+5;
ll n,m,cnt=0;
ll work[N],tree[N];
ll lowbit(ll x){
  return -x&x;
}
void update(ll x,ll y){
  for(ll i=x;i<=N;i+=lowbit(i)){
    tree[i]+=y;
  }
}
ll prefix(ll x){//统计1-x的总值
  ll res=0;
  for(ll i=x;i>=1;i-=lowbit(i)){
    res+=tree[i];
  }
  return res;
}
int main(){
  ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
  cin>>n;
  for(ll i=1;i<=n;i++){
    cin>>work[i];
  }
  for(ll i=n;i>=1;i--){//必须逆序统计，因为要统计的是右边比他小的数量
    cnt+=work[i]*prefix(work[i]-1);//累加右边比他小的数量乘以代价
    update(work[i],1);//给该值出现次数加1
  }
  cout<<cnt;
  return 0;
}
