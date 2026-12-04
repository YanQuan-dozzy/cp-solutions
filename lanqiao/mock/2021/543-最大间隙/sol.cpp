#include <bits/stdc++.h>
using namespace std;
int a[1005];
int main(){
    int n; scanf("%d",&n);
    for(int i=0;i<n;i++) scanf("%d",&a[i]);
    int ans=0;
    for(int i=1;i<n;i++) ans=max(ans, a[i]-a[i-1]);
    printf("%d\n", ans);
    return 0;
}
