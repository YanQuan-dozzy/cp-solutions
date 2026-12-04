#include <bits/stdc++.h>
using namespace std;
int a[1005];
int main(){
    int n; scanf("%d",&n);
    for(int i=1;i<=n;i++) scanf("%d",&a[i]);
    int best=1, cur=1;
    for(int i=2;i<=n;i++){
        if(a[i]>a[i-1]) cur++;
        else cur=1;
        best=max(best,cur);
    }
    printf("%d\n",best);
    return 0;
}
