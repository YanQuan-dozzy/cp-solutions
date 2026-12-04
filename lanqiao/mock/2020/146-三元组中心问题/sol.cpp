#include <bits/stdc++.h>
using namespace std;
int a[1005], pre[1005], suf[1005];
int main(){
    int n; scanf("%d",&n);
    for(int i=1;i<=n;i++) scanf("%d",&a[i]);
    pre[0]=INT_MAX;
    for(int i=1;i<=n;i++) pre[i]=min(pre[i-1],a[i]);
    suf[n+1]=INT_MIN;
    for(int i=n;i>=1;i--) suf[i]=max(suf[i+1],a[i]);
    int cnt=0;
    for(int j=2;j<n;j++){
        if(pre[j-1]<a[j] && suf[j+1]>a[j]) cnt++;
    }
    printf("%d\n",cnt);
    return 0;
}
