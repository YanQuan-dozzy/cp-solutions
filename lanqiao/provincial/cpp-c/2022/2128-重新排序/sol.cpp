#include <bits/stdc++.h>
using namespace std;
int n,m;
long long a[100005], cnt_[100005], dif[100005];
int main(){
    scanf("%d",&n);
    for(int i=1;i<=n;i++) scanf("%lld",&a[i]);
    scanf("%d",&m);
    for(int i=0;i<m;i++){
        int l,r; scanf("%d %d",&l,&r);
        dif[l]++; dif[r+1]--;
    }
    long long cur=0, before=0;
    for(int i=1;i<=n;i++){
        cur+=dif[i];
        cnt_[i]=cur;
        before += a[i]*cnt_[i];
    }
    sort(a+1,a+n+1);
    sort(cnt_+1,cnt_+n+1);
    long long after=0;
    for(int i=1;i<=n;i++) after += a[i]*cnt_[i];
    printf("%lld\n", after-before);
    return 0;
}
